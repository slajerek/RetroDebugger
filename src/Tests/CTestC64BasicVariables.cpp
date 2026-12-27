#include "CTestC64BasicVariables.h"
#include "C64BasicSession.h"
#include <algorithm>
#include <memory>

namespace
{
	using namespace C64Basic;

	void Word(Memory &ram, int at, int value)
	{
		ram[at] = (uint8_t)value;
		ram[at + 1] = (uint8_t)(value >> 8);
	}

	// Empty program, A(1)=7. Creating N%=42 shifts the entire array by seven bytes.
	void Fixture(Memory &ram, bool insert)
	{
		ram.fill(0);
		int array = insert ? 0x080A : 0x0803;
		Word(ram, 0x2B, 0x0801);
		Word(ram, 0x2D, 0x0803);
		Word(ram, 0x2F, array);
		Word(ram, 0x31, array + 62);
		Word(ram, 0x33, 0xA000);
		Word(ram, 0x37, 0xA000);
		if (insert)
		{
			ram[0x0803] = 0xCE;
			ram[0x0804] = 0x80;
			ram[0x0806] = 42;
		}
		ram[array] = 'A';
		ram[array + 2] = 62;
		ram[array + 4] = 1;
		ram[array + 6] = 11;
		ram[array + 12] = 0x83;
		ram[array + 13] = 0x60;
	}

	const char *CheckVariables(CSession &s)
	{
		if (s.Update(1, 0) || !s.capture.Requested()) return "Initial capture not requested";
		s.capture.Publish([](CImage &image) { Fixture(image.ram, false); });
		if (!s.Update(2, 0.01) || !s.tables.records.count("A()")) return "Missing array";
		s.selected = "A()";
		s.notes.entries[s.selected].indices = {1};
		CValue value;
		auto selected = [&]()
		{
			return s.selected == "A()" && s.tables.records.count(s.selected)
				&& ReadValue(s.image.ram, s.tables.records.at(s.selected), s.Subscripts(s.selected), value)
				&& value.number == 7;
		};
		if (!selected() || value.address != 0x080F) return "Wrong initial element";
		if (!s.Update(3, 0.05) || s.capture.Requested()) return "Unexpected refresh";
		s.Update(4, 0.11);
		s.capture.Publish([](CImage &image) { Fixture(image.ram, true); });
		if (!s.Update(5, 0.12) || !selected() || value.address != 0x0816) return "Lost element on relocation";
		if (!s.tables.records.count("N%") || !ReadValue(s.image.ram, s.tables.records.at("N%"), {}, value)
			|| value.number != 42) return "Wrong integer payload";
		if (ReadValue(s.image.ram, s.tables.records.at("A()"), {11}, value)) return "Index past upper bound accepted";

		auto &note = s.notes.entries["A()"];
		note.comment = "Old";
		note.suggestion = "New";
		note.evidence = "Line 10";
		CNotes copy;
		const std::string saved = s.notes.Serialize();
		if (!copy.Parse(saved, s.program, s.tables) || copy.Serialize() != saved) return "Notes round trip failed";
		note.indices = {11};
		if (copy.Parse(s.notes.Serialize(), s.program, s.tables) || copy.Parse(saved, "another program", s.tables)
			|| copy.Parse("{", s.program, s.tables) || copy.Serialize() != saved) return "Invalid import changed notes";

		s.Update(6, 0.23);
		s.capture.Publish([](CImage &image) { Fixture(image.ram, false); });
		s.capture.Invalidate();
		if (s.Update(7, 0.24) || !s.capture.Requested()) return "Stale image accepted";
		s.capture.Publish([](CImage &image)
		{
			Fixture(image.ram, true);
			Word(image.ram, 0x2F, 0x0803);
			Word(image.ram, 0x31, 0x0803);
		});
		if (!s.Update(8, 0.25) || !s.tables.records.empty() || !s.selected.empty()) return "CLR exposed stale bytes";

		// 10 A=A+A:PRINT "B":REM C. Same-length edits must invalidate the source index.
		auto source = [](CImage &image, uint8_t variable)
		{
			Memory &ram = image.ram;
			Fixture(ram, false);
			const uint8_t line[] = {variable, 0xB2, variable, 0xAA, variable, ':', 0x99, '"', 'B', '"', ':', 0x8F, 'C', 0};
			int next = 0x0805 + sizeof(line);
			Word(ram, 0x0801, next);
			Word(ram, 0x0803, 10);
			std::copy_n(line, sizeof(line), ram.begin() + 0x0805);
			Word(ram, next, 0);
			for (int p = 0x2D; p <= 0x31; p += 2) Word(ram, p, next + 2);
		};
		s.Update(9, 0.36);
		s.capture.Publish([&](CImage &image) { source(image, 'A'); });
		if (!s.Update(10, 0.37) || s.tables.records.size() != 1 || !s.source.references.count("A")) return "Wrong source names";
		const auto &refs = s.source.references.at("A");
		if (!s.source.complete || refs.reads != std::vector<int>{10} || refs.writes != refs.reads
			|| s.tables.records.at("A").record != -1) return "Read/write sites not distinct";
		s.notes.dirty = true;
		s.Update(11, 0.48);
		s.capture.Publish([&](CImage &image) { source(image, 'Z'); });
		if (!s.Update(12, 0.49) || !s.tables.records.count("Z") || s.tables.records.count("A")
			|| s.NotesMatch() || !s.notes.dirty) return "Source edit reused stale notes or references";
		s.Update(13, 0.6);
		s.capture.Publish([&](CImage &image) { source(image, 'Z'); Word(image.ram, 0x0801, 0x0801); });
		if (s.Update(14, 0.61)) return "Cyclic line link accepted";
		s.Update(15, 0.72);
		s.capture.Publish([](CImage &image) { Fixture(image.ram, false); image.ram[0x0805] = 0; });
		if (s.Update(16, 0.73)) return "Zero-length array accepted";
		return nullptr;
	}
}

void CTestC64BasicVariables::Run(ITestCallback *cb)
{
	callback = cb;
	isRunning = true;
	auto session = std::make_unique<C64Basic::CSession>();
	const char *failure = CheckVariables(*session);
	TestCompleted(!failure, failure ? failure : "BASIC V2 capture, selection, references and notes verified");
}
