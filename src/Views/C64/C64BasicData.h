#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace C64Basic
{
	using Memory = std::array<uint8_t, 65536>;
	using Indices = std::vector<int>;

	enum class Type { Float, Integer, String, Function };

	struct CVariable
	{
		Type type = Type::Float;
		int record = -1;  // No allocation for a name found only in the program.
		int base = -1;    // Scalar payload or first array element, not the name bytes.
		int stride = 0;
		Indices dimensions;  // Counts in subscript order, not upper bounds.
	};

	struct CValue
	{
		int address = -1;
		int stringAddress = -1;
		int stringLength = 0;
		double number = 0;
		std::string text;
	};

	struct CTables
	{
		int text = 0, variables = 0, arrays = 0, end = 0, stringBottom = 0, top = 0;
		std::map<std::string, CVariable> records;
	};

	struct CReferences
	{
		std::vector<int> reads, writes;
		bool readsComplete = true, writesComplete = true;
	};

	struct CSource
	{
		std::map<std::string, CReferences> references;
		std::map<int, int> lineAddresses;
		bool complete = true;
	};

	bool DecodeTables(const Memory &ram, CTables &tables, std::string &error);
	bool ReadValue(const Memory &ram, const CVariable &variable, const Indices &indices, CValue &value);
	bool IndexSource(const Memory &ram, int text, int variables, CSource &source);
}
