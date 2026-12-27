#include "C64BasicData.h"

#include <set>
#include <utility>

namespace C64Basic
{
namespace
{
	// Stock BASIC V2 tokens.  The index describes explicit source operands,
	// not execution, incidental ROM writes, or accesses through POKE/SYS.
	enum
	{
		End = 0x80, For, Next, Data, InputFile, Input, Dim, Read, Let,
		Goto, Run, If, Restore, Gosub, Return, Rem, Stop, On, Wait,
		Load, Save, Verify, Def, Poke, PrintFile, Print, Cont, List,
		Clr, Cmd, Sys, Open, Close, Get, New, Tab, To, Fn, Spc, Then,
		Not, Step, Plus, Minus, Multiply, Divide, Power, And, Or,
		Greater, Equal, Less, Sgn, Int, Abs, Usr, Fre, Pos, Sqr, Rnd,
		Log, Exp, Cos, Sin, Tan, Atn, Peek, Len, Str, Val, Asc, Chr,
		Left, Right, Mid, Go
	};

	struct CToken
	{
		enum class Kind { Symbol, Name, Number, Literal, Unknown };
		Kind kind;
		int symbol = 0;
		std::string name;
	};

	using Tokens = std::vector<CToken>;

	bool Letter(int c)
	{
		return c >= 'A' && c <= 'Z';
	}

	bool Digit(int c)
	{
		return c >= '0' && c <= '9';
	}

	bool Is(const Tokens &tokens, int i, int symbol)
	{
		return i >= 0 && i < (int)tokens.size()
			&& tokens[i].kind == CToken::Kind::Symbol && tokens[i].symbol == symbol;
	}

	Tokens Tokenize(const Memory &ram, int begin, int end)
	{
		// BASIC ignores spaces even within an identifier or number.  Quoted
		// text remains opaque, including an unterminated end-of-line string.
		std::vector<int> bytes;
		bool quoted = false;
		for (int p = begin; p < end; p++)
		{
			int c = ram[p];
			if (c == '"') quoted = !quoted;
			if (quoted || c != ' ') bytes.push_back(c);
		}
		Tokens tokens;
		int size = (int)bytes.size();
		for (int p = 0; p < size;)
		{
			int c = bytes[p++];
			if (c == '"')
			{
				while (p < size && bytes[p] != '"') p++;
				if (p < size) p++;
				tokens.push_back({CToken::Kind::Literal, 0, {}});
			}
			else if (Letter(c))
			{
				std::string name(1, (char)c);
				while (p < size && (Letter(bytes[p]) || Digit(bytes[p])))
				{
					if (name.size() < 2) name += (char)bytes[p];
					p++;
				}
				if (p < size && (bytes[p] == '$' || bytes[p] == '%')) name += (char)bytes[p++];
				tokens.push_back({CToken::Kind::Name, 0, name});
			}
			else if (Digit(c) || c == '.')
			{
				bool digits = Digit(c);
				while (p < size && Digit(bytes[p])) { digits = true; p++; }
				if (c != '.' && p < size && bytes[p] == '.')
				{
					p++;
					while (p < size && Digit(bytes[p])) { digits = true; p++; }
				}
				if (p < size && bytes[p] == 'E')
				{
					p++;
					if (p < size && (bytes[p] == Plus || bytes[p] == Minus)) p++;
					int exponent = p;
					while (p < size && Digit(bytes[p])) p++;
					digits = digits && p > exponent;
				}
				tokens.push_back({digits ? CToken::Kind::Number : CToken::Kind::Unknown, 0, {}});
			}
			else
			{
				bool known = (c >= End && c <= Go) || c == 0xff
					|| c == '(' || c == ')' || c == ',' || c == ';' || c == ':' || c == '#';
				tokens.push_back({known ? CToken::Kind::Symbol : CToken::Kind::Unknown, c, {}});
				if (c == Rem) break;
				if (c == Data)
				{
					bool quote = false;
					while (p < size)
					{
						if (bytes[p] == '"') quote = !quote;
						if (!quote && bytes[p] == ':') break;
						p++;
					}
				}
			}
		}
		return tokens;
	}

	std::string Key(const Tokens &tokens, int i)
	{
		if (Is(tokens, i - 1, Fn)) return "FN " + tokens[i].name;
		return tokens[i].name + (Is(tokens, i + 1, '(') ? "()" : "");
	}

	class CIndexer
	{
	public:
		CSource source;
		std::set<std::string> counters;
		bool hasBareNext = false;
		int line = 0;

		void Access(const std::string &key, bool write)
		{
			auto &sites = write ? source.references[key].writes : source.references[key].reads;
			if (sites.empty() || sites.back() != line) sites.push_back(line);
		}

		void Partial(const Tokens &tokens, int begin, int end, bool reads = true, bool writes = true)
		{
			source.complete = false;
			for (int i = begin; i < end; i++)
			{
				if (tokens[i].kind != CToken::Kind::Name) continue;
				auto &refs = source.references[Key(tokens, i)];
				if (reads) refs.readsComplete = false;
				if (writes) refs.writesComplete = false;
			}
		}

		// A bounded lexical expression walk, deliberately not a type checker or
		// precedence parser.  Only classify names when their operand role is known.
		bool Expression(const Tokens &tokens, int begin, int end, bool print = false,
			const std::string &local = {})
		{
			int depth = 0;
			bool valid = begin < end || print;
			for (int i = begin; i < end; i++)
			{
				const CToken &t = tokens[i];
				if (t.kind == CToken::Kind::Unknown) valid = false;
				if (t.kind != CToken::Kind::Symbol) continue;
				int c = t.symbol;
				if (c == '(' || (print && (c == Tab || c == Spc))) depth++;
				else if (c == ')') { if (--depth < 0) valid = false; }
				else if (c == ',') { if (depth == 0 && !print) valid = false; }
				else if (c == ';') { if (!print || depth != 0) valid = false; }
				else if (c == Fn)
				{
					if (i + 2 >= end || tokens[i + 1].kind != CToken::Kind::Name || !Is(tokens, i + 2, '(')) valid = false;
				}
				else if (c >= Sgn && c <= Mid)
				{
					if (i + 1 >= end || !Is(tokens, i + 1, '(')) valid = false;
				}
				else if (c != 0xff && c != Not && !(c >= Plus && c <= Less)) valid = false;
			}
			valid = valid && depth == 0;
			if (!valid) source.complete = false;
			for (int i = begin; i < end; i++)
			{
				if (tokens[i].kind != CToken::Kind::Name) continue;
				std::string key = Key(tokens, i);
				if (key == local) continue;
				if (valid) Access(key, false);
				else source.references[key].readsComplete = false;
			}
			return valid;
		}

		// Locate a delimiter outside subscript/function parentheses.
		int Find(const Tokens &tokens, int begin, int end, int symbol, int alternative = -1)
		{
			int depth = 0;
			for (int i = begin; i < end; i++)
			{
				if (depth == 0 && (Is(tokens, i, symbol) || Is(tokens, i, alternative))) return i;
				if (Is(tokens, i, '(') || Is(tokens, i, Tab) || Is(tokens, i, Spc)) depth++;
				if (Is(tokens, i, ')')) depth--;
			}
			return end;
		}

		bool Target(const Tokens &tokens, int begin, int end, bool arrayRequired = false, bool scalarRequired = false)
		{
			bool array = Is(tokens, begin + 1, '(');
			bool valid = begin < end && tokens[begin].kind == CToken::Kind::Name
				&& (!arrayRequired || array) && (!scalarRequired || !array);
			if (valid && array)
				valid = end > begin + 3 && Is(tokens, end - 1, ')') && Find(tokens, begin + 2, end - 1, ')') == end - 1;
			else if (valid) valid = end == begin + 1;
			if (!valid)
			{
				Partial(tokens, begin, end);
				return false;
			}
			Access(Key(tokens, begin), true);
			if (array)
			{
				// Commas between subscripts are expression separators, not targets.
				Expressions(tokens, begin + 2, end - 1);
			}
			return true;
		}

		void Expressions(const Tokens &tokens, int begin, int end)
		{
			for (int p = begin; ;)
			{
				int q = Find(tokens, p, end, ',');
				Expression(tokens, p, q);
				if (q == end) break;
				p = q + 1;
			}
		}

		void Targets(const Tokens &tokens, int begin, int end, bool dim = false)
		{
			for (int p = begin; ;)
			{
				int q = Find(tokens, p, end, ',');
				Target(tokens, p, q, dim);
				if (q == end) break;
				p = q + 1;
			}
		}

		void Definition(const Tokens &tokens, int begin, int end)
		{
			// DEF FN name(formal)=body.  Only the scalar formal is local;
			// a same-spelled array in the body remains a global reference.
			if (begin + 7 >= end || !Is(tokens, begin + 1, Fn)
				|| tokens[begin + 2].kind != CToken::Kind::Name
				|| !Is(tokens, begin + 3, '(') || tokens[begin + 4].kind != CToken::Kind::Name
				|| !Is(tokens, begin + 5, ')') || !Is(tokens, begin + 6, Equal)
				|| tokens[begin + 2].name.find_first_of("%$") != std::string::npos
				|| tokens[begin + 4].name.find_first_of("%$") != std::string::npos)
			{
				Partial(tokens, begin, end);
				return;
			}
			Access("FN " + tokens[begin + 2].name, true);
			Expression(tokens, begin + 7, end, false, tokens[begin + 4].name);
		}

		void Statement(const Tokens &tokens, int begin, int end)
		{
			if (begin == end) return;
			int op = tokens[begin].symbol;
			if (tokens[begin].kind == CToken::Kind::Name || Is(tokens, begin, Let))
			{
				int p = begin + (op == Let);
				int equal = Find(tokens, p, end, Equal);
				if (equal == end) Partial(tokens, begin, end);
				else
				{
					Target(tokens, p, equal);
					Expression(tokens, equal + 1, end);
				}
			}
			else if (op == For)
			{
				int equal = Find(tokens, begin + 1, end, Equal);
				int to = Find(tokens, equal + 1, end, To);
				int step = Find(tokens, to + 1, end, Step);
				if (equal == end || to == end) Partial(tokens, begin, end);
				else
				{
					if (Target(tokens, begin + 1, equal, false, true)) counters.insert(tokens[begin + 1].name);
					Expression(tokens, equal + 1, to);
					Expression(tokens, to + 1, step);
					if (step < end) Expression(tokens, step + 1, end);
				}
			}
			else if (op == Next)
			{
				if (begin + 1 == end) hasBareNext = true;
				else
				{
					for (int p = begin + 1; ;)
					{
						int q = Find(tokens, p, end, ',');
						if (p + 1 == q && tokens[p].kind == CToken::Kind::Name)
						{
							Access(tokens[p].name, false);
							Access(tokens[p].name, true);
						}
						else Partial(tokens, p, q);
						if (q == end) break;
						p = q + 1;
					}
				}
			}
			else if (op == Dim || op == Read || op == Input || op == InputFile || op == Get)
			{
				int p = begin + 1;
				if (op == InputFile || (op == Get && Is(tokens, p, '#')))
				{
					if (op == Get) p++;
					int comma = Find(tokens, p, end, ',');
					Expression(tokens, p, comma);
					p = comma < end ? comma + 1 : end;
				}
				else if (op == Input && p < end && tokens[p].kind == CToken::Kind::Literal)
				{
					if (!Is(tokens, p + 1, ';')) { Partial(tokens, begin, end); return; }
					p += 2;
				}
				Targets(tokens, p, end, op == Dim);
			}
			else if (op == Def) Definition(tokens, begin, end);
			else if (op == Print || op == PrintFile)
			{
				int p = begin + 1;
				if (op == PrintFile)
				{
					int comma = Find(tokens, p, end, ',');
					Expression(tokens, p, comma);
					p = comma < end ? comma + 1 : end;
				}
				Expression(tokens, p, end, true);
			}
			else if (op == On)
			{
				int branch = Find(tokens, begin + 1, end, Goto);
				if (branch == end) branch = Find(tokens, begin + 1, end, Gosub);
				Expression(tokens, begin + 1, branch);
				if (branch == end) source.complete = false;
				else LineNumbers(tokens, branch + 1, end, true);
			}
			else if (op == Goto || op == Gosub || op == Run || op == List || op == Go)
			{
				int p = begin + 1;
				if (op == Go)
				{
					if (!Is(tokens, p, To)) { Partial(tokens, begin, end); return; }
					p++;
				}
				LineNumbers(tokens, p, end, false, op == List, op == Run || op == List);
			}
			else if (op == Wait || op == Poke || op == Open)
				Expressions(tokens, begin + 1, end);
			else if (op == Load || op == Save || op == Verify)
			{
				if (begin + 1 < end) Expressions(tokens, begin + 1, end);
			}
			else if (op == Cmd)
			{
				int comma = Find(tokens, begin + 1, end, ',');
				Expression(tokens, begin + 1, comma);
				if (comma < end) Expression(tokens, comma + 1, end, true);
			}
			else if (op == Close || op == Sys)
				Expression(tokens, begin + 1, end);
			else if (op == End || op == Stop || op == Cont || op == Clr || op == New
				|| op == Restore || op == Return || op == Data || op == Rem)
			{
				if (begin + 1 != end) Partial(tokens, begin, end);
			}
			else Partial(tokens, begin, end);
		}

		void LineNumbers(const Tokens &tokens, int begin, int end, bool multiple,
			bool range = false, bool optional = false)
		{
			bool valid = begin < end || optional;
			for (int i = begin; i < end; i++)
			{
				if (tokens[i].kind == CToken::Kind::Number) continue;
				if ((multiple && Is(tokens, i, ',')) || (range && Is(tokens, i, Minus))) continue;
				valid = false;
			}
			if (!valid) Partial(tokens, begin, end);
		}

		void Line(const Tokens &tokens)
		{
			int end = 0;
			for (int begin = 0; begin < (int)tokens.size();)
			{
				if (begin >= end)
				{
					end = begin;
					while (end < (int)tokens.size() && !Is(tokens, end, ':')) end++;
				}
				// IF ... THEN starts another statement without a colon.  IF ...
				// GOTO is also stock syntax.  Iterate rather than recurse on IFs.
				if (Is(tokens, begin, If))
				{
					int branch = Find(tokens, begin + 1, end, Then, Goto);
					Expression(tokens, begin + 1, branch);
					if (branch == end) { source.complete = false; begin = end + 1; }
					else if (Is(tokens, branch, Goto)) begin = branch;
					else
					{
						begin = branch + 1;
						if (begin < end && tokens[begin].kind == CToken::Kind::Number)
						{
							LineNumbers(tokens, begin, end, false);
							begin = end + 1;
						}
						else if (begin == end) source.complete = false;
					}
				}
				else
				{
					Statement(tokens, begin, end);
					begin = end + 1;
				}
			}
		}

		void Finish()
		{
			if (!hasBareNext) return;
			// Runtime loop stacks and jumps need not match lexical FOR/NEXT
			// nesting.  Do not invent a pairing, even for the nearest FOR.
			source.complete = false;
			for (const auto &key : counters)
			{
				auto &refs = source.references[key];
				refs.readsComplete = refs.writesComplete = false;
			}
		}
	};
}

bool IndexSource(const Memory &ram, int text, int variables, CSource &source)
{
	source = CSource();
	// A zero link is the two-byte end marker, including for an empty program.
	// VARTAB must immediately follow it.  Never follow links outside this span.
	if (text < 0 || variables < 0 || variables > (int)ram.size()
		|| text > variables || variables - text < 2) return false;
	CIndexer index;
	int p = text;
	int previous = -1;
	for (;;)
	{
		if (p > variables - 2) return false;
		int next = ram[p] | (ram[p + 1] << 8);
		if (next == 0)
		{
			if (p + 2 != variables) return false;
			break;
		}
		if (next < p + 5 || next > variables - 2) return false;
		int number = ram[p + 2] | (ram[p + 3] << 8);
		if (number <= previous || number > 63999) return false;
		for (int q = p + 4; q < next - 1; q++)
			if (ram[q] == 0) return false;
		if (ram[next - 1] != 0) return false;
		index.source.lineAddresses[number] = p;
		previous = number;
		p = next;
	}
	for (const auto &entry : index.source.lineAddresses)
	{
		index.line = entry.first;
		int address = entry.second;
		int next = ram[address] | (ram[address + 1] << 8);
		index.Line(Tokenize(ram, address + 4, next - 1));
	}
	index.Finish();
	source = std::move(index.source);
	return true;
}
}
