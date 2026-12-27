#pragma once

#include "CTest.h"

class CTestC64BasicVariables : public CTest
{
public:
	const char *GetName() override { return "C64BasicVariables"; }
	void Run(ITestCallback *callback) override;
	void Cancel() override { isRunning = false; }
};
