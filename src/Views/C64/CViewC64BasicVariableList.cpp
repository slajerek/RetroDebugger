#include "CViewC64BasicVariableList.h"
#include "CViewC64.h"
#include "CViewDataDump.h"
#include "CLayoutParameter.h"
#include "CGuiFontManager.h"
#include "imgui_internal.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>

using namespace C64Basic;

namespace
{
	const char *types[] = { "Float", "Integer", "String", "Function" };
	const ImVec4 colors[] = {
		ImVec4(0.46f, 0.69f, 0.98f, 1), ImVec4(0.77f, 0.58f, 0.99f, 1),
		ImVec4(0.91f, 0.73f, 0.35f, 1), ImVec4(0.94f, 0.53f, 0.70f, 1)
	};

	std::string Element(const std::string &name, const Indices &indices)
	{
		if (indices.empty()) return name;
		std::string result = name.substr(0, name.size() - 1);
		for (int index : indices)
		{
			if (result.back() != '(') result += ',';
			result += std::to_string(index);
		}
		return result + ')';
	}

	std::string Count(int n, bool complete)
	{
		if (complete) return std::to_string(n);
		return n ? std::to_string(n) + "+" : "?";
	}

	// Never truncate the user's previous notes on a short write or close failure.
	bool SaveNotes(const std::filesystem::path &file, const std::string &data)
	{
		auto temp = file;
		temp += ".tmp";
#ifdef _WIN32
		FILE *stream = _wfopen(temp.c_str(), L"wbx");
#else
		FILE *stream = fopen(temp.c_str(), "wbx");
#endif
		if (!stream) return false;
		bool written = fwrite(data.data(), 1, data.size(), stream) == data.size();
		std::error_code error;
		if (fclose(stream) == 0 && written)
		{
			std::filesystem::rename(temp, file, error);
			if (!error) return true;
		}
		std::filesystem::remove(temp, error);
		return false;
	}

	void NextControl(float width)
	{
		if (ImGui::GetItemRectMax().x + ImGui::GetStyle().ItemSpacing.x + width <
			ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x)
			ImGui::SameLine();
	}
}

CViewC64BasicVariableList::CViewC64BasicVariableList(const char *name, float x, float y, float z, float width, float height,
												   CSession &session)
: CGuiView(name, x, y, z, width, height), session(session), fontSize(gDefaultFontSize), extension("json"), extensions{&extension}
{
	AddLayoutParameter(new CLayoutParameterFloat("Font Size", &fontSize, 4.0f, 64.0f));
}

void CViewC64BasicVariableList::BuildRows()
{
	generation = session.generation;
	rebuild = false;
	rows.clear();
	for (const auto &entry : session.tables.records)
	{
		const std::string &name = entry.first;
		const CVariable &v = entry.second;
		bool array = name.back() == ')';
		int category = array ? 2 : v.type == Type::Function ? 3 : 1;
		if ((group && group != category) || (type && type != (int)v.type + 1)) continue;
		const auto &note = session.Annotation(name);
		if ((filter == 1 && v.record < 0) || (filter == 2 && v.record >= 0)
			|| (filter == 3 && note.comment.empty()) || (filter == 4 && note.suggestion.empty())) continue;

		CRow row;
		row.name = name;
		row.type = v.type;
		Indices subscripts = session.Subscripts(name);
		row.element = Element(name, subscripts);
		if (ReadValue(session.image.ram, v, subscripts, row.value))
		{
			char address[8];
			snprintf(address, sizeof(address), "$%04X", row.value.address);
			row.address = address;
		}
		if (search[0] && !ImStristr(name.c_str(), nullptr, search, nullptr) && !ImStristr(row.element.c_str(), nullptr, search, nullptr)
			&& !ImStristr(types[(int)v.type], nullptr, search, nullptr) && !ImStristr(row.address.c_str(), nullptr, search, nullptr)
			&& !ImStristr(row.value.text.c_str(), nullptr, search, nullptr) && !ImStristr(note.comment.c_str(), nullptr, search, nullptr)
			&& !ImStristr(note.suggestion.c_str(), nullptr, search, nullptr)) continue;

		auto ref = session.source.references.find(name);
		if (ref != session.source.references.end())
		{
			row.reads = (int)ref->second.reads.size();
			row.writes = (int)ref->second.writes.size();
			row.readsComplete = ref->second.readsComplete;
			row.writesComplete = ref->second.writesComplete;
		}
		else
		{
			row.reads = row.writes = 0;
			row.readsComplete = row.writesComplete = session.source.complete;
		}
		rows.push_back(std::move(row));
	}
	if (sortColumn < 0) return;
	std::stable_sort(rows.begin(), rows.end(), [this](const CRow &a, const CRow &b)
	{
		const CRow &x = descending ? b : a;
		const CRow &y = descending ? a : b;
		auto missing = [this](const CRow &r)
		{
			if (sortColumn == 4) return !r.readsComplete && !r.reads;
			if (sortColumn == 5) return !r.writesComplete && !r.writes;
			return (sortColumn == 2 || sortColumn == 3) && r.value.address < 0;
		};
		if (missing(a) != missing(b)) return missing(b);
		switch (sortColumn)
		{
			case 1: return x.type < y.type;
			case 2:
				if ((int)x.type < 2 && (int)y.type < 2) return x.value.number < y.value.number;
				if (x.type != y.type) return x.type < y.type;
				return x.value.text < y.value.text;
			case 3: return x.value.address < y.value.address;
			case 4: return x.reads < y.reads;
			case 5: return x.writes < y.writes;
			case 6: return session.Annotation(x.name).comment < session.Annotation(y.name).comment;
			default: return x.name < y.name;
		}
	});
}

void CViewC64BasicVariableList::RenderImGui()
{
	PreRenderImGui();
	if (visible && !ImGui::GetCurrentWindow()->SkipItems)
	{
		ImGui::PushFont(nullptr, std::clamp(fontSize, 4.0f, 64.0f));
		RenderContents();
		ImGui::PopFont();
	}
	PostRenderImGui();
}

void CViewC64BasicVariableList::RenderContents()
{
	bool current = session.Update(ImGui::GetFrameCount(), ImGui::GetTime());
	ApplyFile();
	if (openDeadline != 0)
	{
		ImGui::TextDisabled("Checking BASIC program before opening notes...");
		return;
	}
	float unit = ImGui::GetFontSize();
	ImGui::TextDisabled("Commodore BASIC V2 layout");
	if (current)
	{
		NextControl(10 * unit);
		ImGui::TextDisabled("Frame %u", session.image.frame);
		ImGui::SetItemTooltip("Cycle %llu. Sampled RAM, not a statement boundary.", (unsigned long long)session.image.cycle);
	}
	if (session.notes.dirty)
	{
		NextControl(7 * unit);
		ImGui::TextColored(colors[2], "Unsaved");
	}
	NextControl(4 * unit);
	ImGui::BeginDisabled(!current);
	if (ImGui::Button("Open..."))
	{
		if (session.notes.dirty) ImGui::OpenPopup("Replace notes?");
		else ChooseFile(false);
	}
	ImGui::EndDisabled();
	NextControl(6 * unit);
	ImGui::BeginDisabled(session.notes.program.empty());
	if (ImGui::Button("Save as...")) ChooseFile(true);
	ImGui::EndDisabled();
	if (ImGui::BeginPopupModal("Replace notes?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::TextUnformatted("Opening a valid file will replace unsaved notes.");
		if (ImGui::Button("Choose file")) { ImGui::CloseCurrentPopup(); ChooseFile(false); }
		ImGui::SameLine();
		if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
		ImGui::EndPopup();
	}
	if (!message.empty())
	{
		ImGui::TextWrapped("%s", message.c_str());
		ImGui::SameLine();
		if (ImGui::SmallButton("x##dismiss")) message.clear();
	}
	if (!current)
	{
		ImGui::TextWrapped("%s", session.error.c_str());
		return;
	}

	if (!session.NotesMatch())
	{
		ImGui::TextWrapped("Unsaved notes belong to a different program. Save or discard them before editing here.");
		if (ImGui::Button("Discard previous notes...")) ImGui::OpenPopup("Discard notes?");
		if (ImGui::BeginPopupModal("Discard notes?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			if (ImGui::Button("Discard"))
			{
				session.notes = CNotes();
				session.notes.program = session.program;
				rebuild = true;
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
		}
	}
	ImGui::SetNextItemWidth(12 * unit);
	if (ImGui::InputTextWithHint("##search", "Find variable...", search, sizeof(search))) rebuild = true;
	NextControl(8 * unit);
	ImGui::SetNextItemWidth(8 * unit);
	if (ImGui::Combo("##category", &group, "All\0Scalars\0Arrays\0FN\0")) rebuild = true;
	NextControl(8 * unit);
	ImGui::SetNextItemWidth(8 * unit);
	if (ImGui::Combo("##types", &type, "All types\0Float\0Integer\0String\0Function\0")) rebuild = true;
	NextControl(10 * unit);
	ImGui::SetNextItemWidth(10 * unit);
	if (ImGui::Combo("##filter", &filter, "All records\0In RAM\0Source only\0Commented\0Suggestions\0")) rebuild = true;
	NextControl(5 * unit);
	if (ImGui::Button("Reset"))
	{
		search[0] = 0;
		group = type = filter = 0;
		rebuild = true;
	}
	ImGui::SetItemTooltip("Clear search and filters");
	if (session.NotesMatch())
	{
		int count = 0;
		std::string first;
		for (const auto &entry : session.notes.entries)
		{
			if (entry.second.suggestion.empty()) continue;
			if (!count++) first = entry.first;
		}
		if (count)
		{
			NextControl(9 * unit);
			if (ImGui::Button(("Review (" + std::to_string(count) + ")").c_str()))
			{
				popupProgram = session.program;
				popupName = first;
				ImGui::OpenPopup("Review suggestion");
			}
		}
	}
	RenderTable();
	RenderPopups();
}

void CViewC64BasicVariableList::RenderTable()
{
	const char *popup = nullptr;
	float unit = ImGui::GetFontSize();
	float height = ImGui::GetContentRegionAvail().y - ImGui::GetFrameHeightWithSpacing();
	if (height < ImGui::GetFrameHeight()) return;
	ImGuiTableFlags flags = ImGuiTableFlags_ScrollY | ImGuiTableFlags_ScrollX | ImGuiTableFlags_Borders
		| ImGuiTableFlags_RowBg | ImGuiTableFlags_Sortable | ImGuiTableFlags_SortTristate
		| ImGuiTableFlags_Resizable | ImGuiTableFlags_Hideable | ImGuiTableFlags_Reorderable;
	if (ImGui::BeginTable("##BasicVariables", 7, flags, ImVec2(0, height)))
	{
		ImGui::TableSetupScrollFreeze(1, 1);
		ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoHide, unit * 8);
		ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, unit * 6);
		ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthFixed, unit * 10);
		ImGui::TableSetupColumn("Address", ImGuiTableColumnFlags_WidthFixed, unit * 6);
		ImGui::TableSetupColumn("Reads", ImGuiTableColumnFlags_WidthFixed, unit * 5);
		ImGui::TableSetupColumn("Writes", ImGuiTableColumnFlags_WidthFixed, unit * 5);
		ImGui::TableSetupColumn("Comment", ImGuiTableColumnFlags_WidthFixed, unit * 16);
		ImGui::TableHeadersRow();
		if (auto *sort = ImGui::TableGetSortSpecs(); sort && sort->SpecsDirty)
		{
			sortColumn = sort->SpecsCount ? sort->Specs[0].ColumnIndex : -1;
			descending = sort->SpecsCount && sort->Specs[0].SortDirection == ImGuiSortDirection_Descending;
			sort->SpecsDirty = false;
			rebuild = true;
		}
		if (rebuild || generation != session.generation) BuildRows();
		ImGuiListClipper clipper;
		clipper.Begin((int)rows.size());
		while (clipper.Step())
		{
			for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
			{
				const auto &row = rows[i];
				const auto &v = session.tables.records.at(row.name);
				const auto &note = session.Annotation(row.name);
				const ImVec4 &color = colors[(int)row.type];
				ImGui::PushID(row.name.c_str());
				ImGui::TableNextRow(0, ImGui::GetFrameHeight() + 2 * ImGui::GetStyle().CellPadding.y);
				if (row.name == session.selected)
					ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(ImGuiCol_Header));
				ImGui::TableSetColumnIndex(0);
				ImGui::AlignTextToFramePadding();
				if (ImGui::Selectable(row.element.c_str(), false))
				{
					session.selected = row.name;
					if (!v.dimensions.empty() && session.NotesMatch())
					{
						indices = session.Subscripts(row.name);
						popup = "Array element";
					}
				}
				if (!v.dimensions.empty()) ImGui::SetItemTooltip("%s: click to select subscripts", row.element.c_str());
				if (ImGui::TableSetColumnIndex(1))
				{
					ImGui::TextColored(color, "%s", types[(int)row.type]);
					if (row.type == Type::Float) ImGui::SetItemTooltip("Floating-point");
				}
				if (ImGui::TableSetColumnIndex(2))
				{
					if (row.value.address < 0) ImGui::TextDisabled("%s", row.value.text.c_str());
					else ImGui::TextUnformatted(row.value.text.c_str());
					if (ImGui::IsItemClicked()) session.selected = row.name;
					ImGui::SetItemTooltip("%s", row.value.text.c_str());
				}
				if (ImGui::TableSetColumnIndex(3))
				{
					if (row.address.empty()) ImGui::TextDisabled("--");
					else
					{
						if (ImGui::Selectable(row.address.c_str()))
						{
							session.selected = row.name;
							viewC64->viewC64MemoryDataDump->SetVisible(true);
							viewC64->viewC64MemoryDataDump->ScrollToAddress(row.value.address);
						}
						if (ImGui::IsItemHovered())
						{
							ImGui::BeginTooltip();
							ImGui::Text("Record $%04X  /  %s %s", v.record, row.type == Type::String ? "Descriptor" : "Payload", row.address.c_str());
							if (row.value.stringLength) ImGui::Text("Text $%04X  /  %d bytes", row.value.stringAddress, row.value.stringLength);
							ImGui::TextDisabled("Click to open C64 Memory at this address");
							ImGui::EndTooltip();
						}
					}
				}
				for (int field = 0; field < 2; field++)
				{
					if (!ImGui::TableSetColumnIndex(4 + field)) continue;
					ImGui::PushID(field);
					bool complete = field ? row.writesComplete : row.readsComplete;
					if (ImGui::Selectable(Count(field ? row.writes : row.reads, complete).c_str()))
					{
						session.selected = row.name;
						showWrites = field != 0;
						popup = "BASIC references";
					}
					ImGui::SetItemTooltip("%s", complete ? "Distinct BASIC lines. Click for references." : "Partial: + means at least this many lines, ? means unknown.");
					ImGui::PopID();
				}
				if (ImGui::TableSetColumnIndex(6))
				{
					if (!note.suggestion.empty())
					{
						if (ImGui::SmallButton("?"))
						{
							session.selected = row.name;
							popup = "Review suggestion";
						}
						ImGui::SetItemTooltip("Suggested: %s", note.suggestion.c_str());
						ImGui::SameLine();
					}
					char comment[161];
					snprintf(comment, sizeof(comment), "%s", note.comment.c_str());
					ImGui::SetNextItemWidth(-1);
					ImGui::BeginDisabled(!session.NotesMatch());
					if (ImGui::InputTextWithHint("##comment", note.suggestion.empty() ? "..." : note.suggestion.c_str(), comment, sizeof(comment)))
					{
						session.notes.entries[row.name].comment = comment;
						session.notes.dirty = rebuild = true;
					}
					if (ImGui::IsItemActivated()) session.selected = row.name;
					ImGui::EndDisabled();
				}
				ImGui::PopID();
			}
		}
		// The scrolling table is a child window. Leave header clicks to
		// its column menu and forward body clicks to the view menu.
		bool context = ImGui::IsMouseReleased(ImGuiMouseButton_Right) && ImGui::IsWindowHovered();
		ImGui::EndTable();
		if (context) ImGui::OpenPopup("CGuiViewContextMenu", ImGuiPopupFlags_NoOpenOverExistingPopup);
	}
	if (popup)
	{
		popupProgram = session.program;
		popupName = session.selected;
		ImGui::OpenPopup(popup);
	}
	ImGui::TextDisabled("%d of %d  /  %s", (int)rows.size(), (int)session.tables.records.size(),
		session.source.complete ? "Static BASIC lines" : "Partial references (+ / ?)");
	if (!session.selected.empty())
	{
		ImGui::SameLine();
		ImGui::TextUnformatted(Element(session.selected, session.Subscripts(session.selected)).c_str());
	}
}

void CViewC64BasicVariableList::RenderPopups()
{
	const bool same = popupProgram == session.program;
	auto record = session.tables.records.find(popupName);
	float unit = ImGui::GetFontSize();
	if (ImGui::BeginPopup("Array element"))
	{
		if (!same || !session.NotesMatch() || record == session.tables.records.end() || indices.empty()
			|| indices.size() != record->second.dimensions.size())
			ImGui::CloseCurrentPopup();
		else
		{
			const auto &v = record->second;
			ImGui::Text("%s  /  Display only", popupName.c_str());
			for (size_t i = 0; i < indices.size(); i++)
			{
				ImGui::PushID((int)i);
				ImGui::SetNextItemWidth(10 * unit);
				ImGui::InputInt("##index", &indices[i]);
				ImGui::SameLine();
				ImGui::Text("0 through %d", v.dimensions[i] - 1);
				ImGui::PopID();
			}
			CValue value;
			bool ok = ReadValue(session.image.ram, v, indices, value);
			if (ok) ImGui::Text("$%04X  %s", value.address, value.text.c_str());
			else ImGui::TextDisabled("Invalid subscripts or value");
			ImGui::BeginDisabled(!ok);
			if (ImGui::Button("Select"))
			{
				session.notes.entries[popupName].indices = indices;
				session.notes.dirty = rebuild = true;
				ImGui::CloseCurrentPopup();
			}
			ImGui::EndDisabled();
			ImGui::SameLine();
			if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
	if (ImGui::BeginPopup("BASIC references"))
	{
		if (!same || record == session.tables.records.end()) ImGui::CloseCurrentPopup();
		else
		{
			ImGui::Text("%s  /  %s", popupName.c_str(), popupName.back() == ')' ? "Whole array" : "Static references");
			if (ImGui::RadioButton("Reads", !showWrites)) showWrites = false;
			ImGui::SameLine();
			if (ImGui::RadioButton("Writes", showWrites)) showWrites = true;
			const CReferences empty = {{}, {}, session.source.complete, session.source.complete};
			auto ref = session.source.references.find(popupName);
			const auto &refs = ref == session.source.references.end() ? empty : ref->second;
			const auto &lines = showWrites ? refs.writes : refs.reads;
			bool complete = showWrites ? refs.writesComplete : refs.readsComplete;
			if (!complete) ImGui::TextColored(colors[2], "Partial coverage. Other sites may exist.");
			if (lines.empty()) ImGui::TextDisabled("%s", complete ? "No references" : "No confirmed sites");
			else
			{
				ImGui::TextDisabled("Line  /  Click to see tokenized bytes");
				if (ImGui::BeginChild("##lines", ImVec2(23 * unit, (float)std::min(12, (int)lines.size()) * ImGui::GetTextLineHeightWithSpacing())))
				{
					ImGuiListClipper clipper;
					clipper.Begin((int)lines.size());
					while (clipper.Step())
					{
						for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
						{
							int address = session.source.lineAddresses.at(lines[i]);
							char label[40];
							snprintf(label, sizeof(label), "%5d    $%04X", lines[i], address);
							if (ImGui::Selectable(label))
							{
								viewC64->viewC64MemoryDataDump->SetVisible(true);
								viewC64->viewC64MemoryDataDump->ScrollToAddress(address);
							}
						}
					}
				}
				ImGui::EndChild();
			}
		}
		ImGui::EndPopup();
	}
	if (ImGui::BeginPopup("Review suggestion"))
	{
		auto &entries = session.notes.entries;
		auto it = entries.find(popupName);
		if (!same || !session.NotesMatch() || it == entries.end() || it->second.suggestion.empty()) ImGui::CloseCurrentPopup();
		else
		{
			auto &note = it->second;
			ImGui::PushTextWrapPos(30 * unit);
			ImGui::Text("%s  /  Review suggestion", popupName.c_str());
			ImGui::Separator();
			ImGui::Text("Current: %s", note.comment.empty() ? "(empty)" : note.comment.c_str());
			ImGui::TextColored(colors[0], "Proposed: %s", note.suggestion.c_str());
			ImGui::Text("Evidence: %s", note.evidence.empty() ? "Not supplied" : note.evidence.c_str());
			ImGui::PopTextWrapPos();
			bool accept = ImGui::Button("Accept");
			ImGui::SameLine();
			bool reject = ImGui::Button("Keep current");
			ImGui::SameLine();
			if (ImGui::Button("Next") || accept || reject)
			{
				if (accept) note.comment = note.suggestion;
				if (accept || reject)
				{
					note.suggestion.clear();
					note.evidence.clear();
					session.notes.dirty = rebuild = true;
				}
				do
				{
					if (++it == entries.end()) it = entries.begin();
				} while (it->first != popupName && it->second.suggestion.empty());
				if (it->second.suggestion.empty()) ImGui::CloseCurrentPopup();
				else popupName = it->first;
			}
		}
		ImGui::EndPopup();
	}
}

void CViewC64BasicVariableList::ChooseFile(bool save)
{
	dialogProgram = save ? session.notes.program : session.program;
	CSlrString title(save ? "Save BASIC variable notes" : "Open BASIC variable notes");
	if (save)
	{
		CSlrString filename("basic-notes");
		viewC64->ShowDialogSaveFile(this, &extensions, &filename, nullptr, &title);
	}
	else viewC64->ShowDialogOpenFile(this, &extensions, nullptr, &title);
}

void CViewC64BasicVariableList::SystemDialogFileOpenSelected(CSlrString *path)
{
	DialogResult(path, false);
}

void CViewC64BasicVariableList::SystemDialogFileSaveSelected(CSlrString *path)
{
	DialogResult(path, true);
}

void CViewC64BasicVariableList::DialogResult(CSlrString *path, bool save)
{
	// Native dialogs may call back on another thread. No model access here.
	std::lock_guard<std::mutex> lock(dialogMutex);
	dialogPath = path->GetStdStringUTF8();
	saveDialog = save;
}

void CViewC64BasicVariableList::ApplyFile()
{
	std::string path;
	bool save;
	{
		std::lock_guard<std::mutex> lock(dialogMutex);
		if (dialogPath.empty()) return;
		if (!saveDialog)
		{
			// A blocking chooser can outlive the last sample. Discard even
			// a queued image and let the normal refresh check the program.
			double now = ImGui::GetTime();
			if (openDeadline == 0)
			{
				session.capture.Invalidate();
				openDeadline = now + 2.0;
				return;
			}
			if (now < openDeadline && !session.IsCurrent()) return;
			bool expired = now >= openDeadline;
			openDeadline = 0;
			if (expired)
			{
				dialogPath.clear();
				message = "Could not refresh the BASIC program. No changes made.";
				return;
			}
		}
		path.swap(dialogPath);
		save = saveDialog;
	}
	if (dialogProgram != (save ? session.notes.program : session.program) || (!save && !session.IsCurrent()))
	{
		message = "Program changed or unavailable. No changes made.";
		return;
	}
	try
	{
		std::filesystem::path file(std::u8string(path.begin(), path.end()));
		if (save)
		{
#if defined(LINUX)
			// The Linux dialog appends .json even when the user typed it.
			if (file.extension() == ".json" && file.stem().extension() == ".json")
				file.replace_extension();
#endif
			std::string data = session.notes.Serialize();
			message = "Could not save notes";
			if (data.size() > 1024 * 1024) { message = "Notes exceed the 1 MiB limit"; return; }
			if (!SaveNotes(file, data)) return;
			session.notes.dirty = false;
			if (!session.NotesMatch() && !session.program.empty())
			{
				session.notes = CNotes();
				session.notes.program = session.program;
				rebuild = true;
			}
			message = "Saved variable notes";
		}
		else
		{
			message = "Invalid notes or wrong program. No changes made.";
			std::ifstream stream(file, std::ios::binary | std::ios::ate);
			auto size = stream.tellg();
			if (size <= 0 || size > 1024 * 1024) return;
			std::string text((size_t)size, '\0');
			stream.seekg(0);
			if (!stream.read(text.data(), size) || !session.notes.Parse(text, session.program, session.tables)) return;
			rebuild = true;
			message = "Opened variable notes";
		}
	}
	catch (const std::exception &)
	{
		message = "Could not read or write variable notes";
	}
}
