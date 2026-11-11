#pragma once
#include "BlazeEngine/Core/BlazeEngineCoreDefines.h"
#include "BlazeEngine/Core/String/String.h"

namespace Blaze
{
	class TimeInterval;

	class BLAZE_API ProgramTimePoint
	{
	public:
		ProgramTimePoint();
		ProgramTimePoint(const ProgramTimePoint&) = default;
		ProgramTimePoint(ProgramTimePoint&&) noexcept = default;

		uint64 GetTicks() const;
		ProgramTimePoint& SetTicks(uint64 tick);

		TimeInterval operator-(const ProgramTimePoint&) const;
		ProgramTimePoint operator+(const TimeInterval&) const;
		ProgramTimePoint operator-(const TimeInterval&) const;
		ProgramTimePoint& operator+=(const TimeInterval&);
		ProgramTimePoint& operator-=(const TimeInterval&);
		inline bool operator<(const ProgramTimePoint& other) const { return value < other.value; }
		inline bool operator>(const ProgramTimePoint& other) const { return value > other.value; }
		inline bool operator<=(const ProgramTimePoint& other) const { return value <= other.value; }
		inline bool operator>=(const ProgramTimePoint& other) const { return value >= other.value; }
		inline bool operator==(const ProgramTimePoint& other) const { return value == other.value; }
		inline bool operator!=(const ProgramTimePoint& other) const { return value != other.value; }

		ProgramTimePoint& operator=(const ProgramTimePoint&) = default;
		ProgramTimePoint& operator=(ProgramTimePoint&&) noexcept = default;

		static ProgramTimePoint FromTicks(uint64 ticks);
	private:
		uint64 value;

		static ProgramTimePoint CustomAdd(const ProgramTimePoint& a, const TimeInterval& b);
		static ProgramTimePoint CustomSub(const ProgramTimePoint& a, const TimeInterval& b);
		static TimeInterval CustomSub(const ProgramTimePoint& a, const ProgramTimePoint& b);

		friend class TimeInterval;
	};
}