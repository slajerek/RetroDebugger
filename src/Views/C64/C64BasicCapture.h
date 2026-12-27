#pragma once

#include "C64BasicData.h"
#include <atomic>
#include <mutex>
#include <shared_mutex>

namespace C64Basic
{
	struct CImage
	{
		Memory ram;
		uint64_t epoch = 0, cycle = 0;
		unsigned int frame = 0;
	};

	// Single producer (VICE), single consumer (GUI). Never reset ownership
	// while a copy is in flight. A reset/load invalidates the result instead.
	class CCapture
	{
	public:
		void Invalidate() { ++epoch; }
		uint64_t Epoch() const { return epoch.load(); }
		bool Requested() const { return state.load(std::memory_order_acquire) == State::Requested; }

		void Request()
		{
			State idle = State::Idle;
			state.compare_exchange_strong(idle, State::Requested);
		}

		// Debugger writes can be initiated outside the rendering loop. They
		// need not wait for each other. Only the short RAM copy is exclusive.
		std::shared_mutex edits;

		template<class Copy>
		void Publish(Copy copy)
		{
			std::unique_lock<std::shared_mutex> lock(edits, std::try_to_lock);
			if (!lock.owns_lock() || !Requested())
				return;
			image.epoch = Epoch();
			copy(image);
			state.store(State::Ready, std::memory_order_release);
		}

		bool Consume(CImage &result)
		{
			if (state.load(std::memory_order_acquire) != State::Ready)
				return false;
			bool current = image.epoch == Epoch();
			if (current)
				result = image;
			state.store(State::Idle, std::memory_order_release);
			return current;
		}

	private:
		enum class State { Idle, Requested, Ready };
		std::atomic<State> state { State::Idle };
		std::atomic<uint64_t> epoch { 1 };
		CImage image;
	};
}
