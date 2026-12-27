#pragma once

#include "C64BasicCapture.h"

namespace C64Basic
{
	struct CAnnotation
	{
		std::string comment, suggestion, evidence;
		Indices indices;
	};

	struct CNotes
	{
		std::string program;
		std::map<std::string, CAnnotation> entries;
		bool dirty = false;

		std::string Serialize() const;
		bool Parse(const std::string &json, const std::string &expectedProgram, const CTables &tables);
	};

	// Owned by the C64 interface. Only capture crosses threads. All views
	// use the same accepted image and selection for a given GUI frame.
	class CSession
	{
	public:
		CCapture capture;
		CImage image;
		CTables tables;
		CSource source;
		CNotes notes;
		std::string selected, program, error;
		uint64_t generation = 0;

		bool Update(int guiFrame, double seconds);
		bool IsCurrent() const;
		const CAnnotation &Annotation(const std::string &name) const;
		Indices Subscripts(const std::string &name) const;
		bool NotesMatch() const { return !program.empty() && notes.program == program; }

	private:
		bool Decode();
		int lastFrame = -1, programStart = -1;
		double nextRequest = 0, received = 0;
		uint64_t requestedEpoch = 0;
		bool valid = false;
		std::vector<uint8_t> programBytes;
	};
}
