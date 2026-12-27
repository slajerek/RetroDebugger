#pragma once

#include "CGuiView.h"
#include "CSystemFileDialogCallback.h"
#include "C64BasicSession.h"
#include <list>
#include <mutex>

class CViewC64BasicVariableList : public CGuiView, public CSystemFileDialogCallback
{
public:
	CViewC64BasicVariableList(const char *name, float x, float y, float z, float width, float height,
							 C64Basic::CSession &session);
	void RenderImGui() override;
	void SystemDialogFileOpenSelected(CSlrString *path) override;
	void SystemDialogFileSaveSelected(CSlrString *path) override;

private:
	struct CRow
	{
		std::string name, element, address;
		C64Basic::CValue value;
		C64Basic::Type type;
		int reads, writes;
		bool readsComplete, writesComplete;
	};

	C64Basic::CSession &session;
	float fontSize;
	std::vector<CRow> rows;
	uint64_t generation = 0;
	int group = 0, type = 0, filter = 0, sortColumn = -1;
	bool descending = false, rebuild = true, showWrites = false;
	char search[128] = {};
	C64Basic::Indices indices;
	std::string popupProgram, popupName, message;
	CSlrString extension;
	std::list<CSlrString *> extensions;
	std::mutex dialogMutex;
	std::string dialogPath, dialogProgram;
	bool saveDialog = false;
	double openDeadline = 0;

	void RenderContents();
	void BuildRows();
	void RenderTable();
	void RenderPopups();
	void ChooseFile(bool save);
	void DialogResult(CSlrString *path, bool save);
	void ApplyFile();
};
