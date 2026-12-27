#include "C64BasicData.h"

#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <utility>

namespace C64Basic
{
	namespace
	{
		int Word(const Memory &ram, int address)
		{
			return ram[address] | (ram[address + 1] << 8);
		}

		bool Bounds(const Memory &ram, CTables &tables)
		{
			tables.text = Word(ram, 0x2B);
			tables.variables = Word(ram, 0x2D);
			tables.arrays = Word(ram, 0x2F);
			tables.end = Word(ram, 0x31);
			tables.stringBottom = Word(ram, 0x33);
			tables.top = Word(ram, 0x37);
			// Do not require $0801: programs can relocate TXTTAB.
			return tables.text >= 0x200 && tables.text + 2 <= tables.variables
				&& tables.variables <= tables.arrays && tables.arrays <= tables.end
				&& tables.end <= tables.stringBottom && tables.stringBottom <= tables.top
				&& (tables.arrays - tables.variables) % 7 == 0;
		}

		bool Name(const Memory &ram, int record, std::string &name, Type &type)
		{
			int first = ram[record] & 0x7F, second = ram[record + 1] & 0x7F;
			if (first < 'A' || first > 'Z'
				|| (second && !(second >= 'A' && second <= 'Z')
					&& !(second >= '0' && second <= '9')))
				return false;
			name.assign(1, static_cast<char>(first));
			if (second)
				name += static_cast<char>(second);
			if (ram[record] & 0x80)
			{
				type = (ram[record + 1] & 0x80) ? Type::Integer : Type::Function;
				if (type == Type::Function)
					name = "FN " + name;
				else
					name += '%';
			}
			else
			{
				type = (ram[record + 1] & 0x80) ? Type::String : Type::Float;
				if (type == Type::String)
					name += '$';
			}
			return true;
		}

		int Stride(Type type)
		{
			return type == Type::Integer ? 2 : type == Type::String ? 3 : 5;
		}

		bool Array(const Memory &ram, int record, int end, CVariable &variable, std::string &name)
		{
			if (record < 0 || record > end - 5 || end > 65536
				|| !Name(ram, record, name, variable.type) || variable.type == Type::Function)
				return false;
			int length = Word(ram, record + 2), dimensions = ram[record + 4];
			int header = 5 + 2 * dimensions;
			// ROM $B194 computes this header size with an eight-bit accumulator.
			if (!dimensions || header > 255 || length > end - record || header >= length)
				return false;
			variable.record = record;
			variable.base = record + header;
			variable.stride = Stride(variable.type);
			variable.dimensions.clear();
			int count = 1, capacity = (length - header) / variable.stride;
			// ROM $B261 stores big-endian counts in reverse subscript order.
			for (int i = dimensions - 1; i >= 0; i--)
			{
				int at = record + 5 + 2 * i;
				int dimension = (ram[at] << 8) | ram[at + 1];
				if (!dimension || dimension > capacity / count)
					return false;
				count *= dimension;
				variable.dimensions.push_back(dimension);
			}
			if (count * variable.stride != length - header)
				return false;
			name += "()";
			return true;
		}

		bool Scalar(const Memory &ram, const CTables &tables, int record, CVariable &variable, std::string &name)
		{
			if (record < tables.variables || record > tables.arrays - 7
				|| (record - tables.variables) % 7 != 0 || !Name(ram, record, name, variable.type))
				return false;
			variable.record = record;
			variable.base = record + 2;
			variable.stride = Stride(variable.type);
			return true;
		}
	}

	bool DecodeTables(const Memory &ram, CTables &tables, std::string &error)
	{
		tables = CTables();
		error.clear();
		CTables decoded;
		if (!Bounds(ram, decoded))
		{
			error = "Invalid BASIC workspace pointers or scalar alignment";
			return false;
		}
		for (int record = decoded.variables; record < decoded.end; )
		{
			CVariable variable;
			std::string name;
			bool scalar = record < decoded.arrays;
			if (!(scalar ? Scalar(ram, decoded, record, variable, name)
				: Array(ram, record, decoded.end, variable, name)))
			{
				error = scalar ? "Invalid BASIC scalar record" : "Invalid BASIC array record";
				return false;
			}
			if (!decoded.records.emplace(name, variable).second)
			{
				error = "Duplicate BASIC variable name";
				return false;
			}
			record += scalar ? 7 : Word(ram, record + 2);
		}
		tables = std::move(decoded);
		return true;
	}

	bool ReadValue(const Memory &ram, const CVariable &variable, const Indices &indices, CValue &value)
	{
		value = CValue();
		value.text = variable.record < 0 ? "No slot" : "Invalid value";
		CTables tables;
		if (variable.record < 0 || !Bounds(ram, tables))
			return false;
		CVariable current;
		std::string name;
		bool scalar = variable.dimensions.empty();
		if (!(scalar ? Scalar(ram, tables, variable.record, current, name)
			: variable.record >= tables.arrays && Array(ram, variable.record, tables.end, current, name))
			|| current.type != variable.type || current.base != variable.base
			|| current.stride != variable.stride || current.dimensions != variable.dimensions
			|| indices.size() != current.dimensions.size())
			return false;

		int offset = 0, factor = 1;
		for (size_t i = 0; i < indices.size(); i++)
		{
			if (indices[i] < 0 || indices[i] >= current.dimensions[i])
				return false;
			offset += indices[i] * factor;
			factor *= current.dimensions[i];
		}
		// Array() has bounded the entire product and payload before offset arithmetic.
		int address = current.base + offset * current.stride;
		CValue result;
		result.address = address;
		if (current.type == Type::String)
		{
			int length = ram[address], start = Word(ram, address + 1);
			// Literal-backed descriptors are valid, not just strings in the heap.
			if (length && !((start >= tables.text && start <= tables.variables - length)
				|| (start >= tables.stringBottom && start <= tables.top - length)))
				return false;
			result.stringAddress = start;
			result.stringLength = length;
			result.text = "\"";
			const char *hex = "0123456789ABCDEF";
			for (int i = 0; i < length; i++)
			{
				int byte = ram[start + i];
				if (byte >= 32 && byte < 127)
					result.text += static_cast<char>(byte);
				else
				{
					result.text += "<$";
					result.text += hex[byte >> 4];
					result.text += hex[byte & 15];
					result.text += '>';
				}
			}
			result.text += '"';
		}
		else if (current.type == Type::Function)
		{
			// ROM $B3B3/$B44F stores body, formal-cell pointer, then a spare byte.
			int body = Word(ram, address), formal = Word(ram, address + 2);
			CVariable parameter;
			std::string parameterName;
			if (!body && !formal)
				result.text = "Undefined";
			else if (body < tables.text || body >= tables.variables
				|| !Scalar(ram, tables, formal - 2, parameter, parameterName)
				|| parameter.type != Type::Float)
				return false;
			else
				result.text = name.substr(3) + "(" + parameterName + ")";
		}
		else
		{
			if (current.type == Type::Integer)
			{
				int integer = (ram[address] << 8) | ram[address + 1];
				result.number = integer >= 32768 ? integer - 65536 : integer;
			}
			else if (ram[address])
			{
				uint32_t mantissa = (uint32_t(ram[address + 1] & 0x7F) << 24)
					| (uint32_t(ram[address + 2]) << 16) | (uint32_t(ram[address + 3]) << 8)
					| ram[address + 4];
				result.number = std::ldexp(1.0 + mantissa / 2147483648.0, ram[address] - 129);
				if (ram[address + 1] & 0x80)
					result.number = -result.number;
			}
			std::ostringstream text;
			text.imbue(std::locale::classic());
			text << std::setprecision(9) << result.number;
			result.text = text.str();
		}
		value = std::move(result);
		return true;
	}
}
