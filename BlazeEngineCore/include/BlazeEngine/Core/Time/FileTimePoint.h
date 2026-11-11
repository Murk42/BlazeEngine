#pragma once
#include "BlazeEngine/Core/BlazeEngineCoreDefines.h"
#include "BlazeEngine/Core/String/String.h"

namespace Blaze
{
	class BLAZE_API FileTimePoint
	{
	public:
		FileTimePoint();
		FileTimePoint(const FileTimePoint&) = default;
		FileTimePoint(FileTimePoint&&) noexcept = default;

		uint64 GetTicks() const;
		FileTimePoint& SetTicks(uint64 tick);

		/*
		Formats the time point, converted to the local time zone, using C++20 std::format chrono
		conversion specifiers (see https://en.cppreference.com/w/cpp/chrono/zoned_time/formatter).
		Any text that isn't a specifier is copied as-is, including '{' and '}'.
		Example: Format("%F %T") -> "2001-08-23 14:55:02.1234567"

		%a	Abbreviated weekday name																Thu
		%A	Full weekday name																		Thursday
		%b	Abbreviated month name																	Aug
		%B	Full month name																			August
		%c	Date and time representation															Thu Aug 23 14:55:02 2001
		%C	Year divided by 100 and truncated to integer (00-99)									20
		%d	Day of the month, zero-padded (01-31)													23
		%D	Short MM/DD/YY date, equivalent to %m/%d/%y												08/23/01
		%e	Day of the month, space-padded ( 1-31)													23
		%F	Short YYYY-MM-DD date, equivalent to %Y-%m-%d											2001-08-23
		%g	Week-based year, last two digits (00-99)												01
		%G	Week-based year																			2001
		%h	Abbreviated month name (same as %b)														Aug
		%H	Hour in 24h format (00-23)																14
		%I	Hour in 12h format (01-12)																02
		%j	Day of the year (001-366)																235
		%m	Month as a decimal number (01-12)														08
		%M	Minute (00-59)																			55
		%n	A new-line character
		%p	AM or PM designation																	PM
		%r	12-hour clock time, equivalent to %I:%M:%S %p											02:55:02.1234567 PM
		%R	24-hour HH:MM time, equivalent to %H:%M													14:55
		%S	Seconds with fractional part, 100ns precision (00-60)									02.1234567
		%t	A horizontal-tab character
		%T	ISO 8601 time format, equivalent to %H:%M:%S											14:55:02.1234567
		%u	ISO 8601 weekday as number with Monday as 1 (1-7)										4
		%U	Week number with the first Sunday as the first day of week one (00-53)					33
		%V	ISO 8601 week number (01-53)															34
		%w	Weekday as a decimal number with Sunday as 0 (0-6)										4
		%W	Week number with the first Monday as the first day of week one (00-53)					34
		%x	Date representation																		08/23/01
		%X	Time representation																		14:55:02
		%y	Year, last two digits (00-99)															01
		%Y	Year																					2001
		%z	ISO 8601 offset from UTC (-hhmm or +hhmm)												+0200
		%Ez	Offset from UTC with a colon (-hh:mm or +hh:mm), %Oz is the same						+02:00
		%Z	Time zone abbreviation																	CEST
		%%	A % sign																				%

		%Ec, %EC, %Ex, %EX, %Ey, %EY, %Od, %Oe, %OH, %OI, %Om, %OM, %OS, %Ou, %OU, %OV, %Ow, %OW
		and %Oy are also accepted. They select the alternative representation, which is the
		same as the normal one in the default "C" locale.

		Returns an empty string and logs an error if the format is invalid or the time zone
		can't be determined.
		*/
		String Format(StringView specifiers) const;

		inline bool operator<(const FileTimePoint& other) const { return value < other.value; }
		inline bool operator>(const FileTimePoint& other) const { return value > other.value; }
		inline bool operator<=(const FileTimePoint& other) const { return value <= other.value; }
		inline bool operator>=(const FileTimePoint& other) const { return value >= other.value; }
		inline bool operator==(const FileTimePoint& other) const { return value == other.value; }
		inline bool operator!=(const FileTimePoint& other) const { return value != other.value; }

		FileTimePoint& operator=(const FileTimePoint&) = default;
		FileTimePoint& operator=(FileTimePoint&&) noexcept = default;

		static FileTimePoint FromTicks(uint64 ticks);
	private:
		uint64 value;

		FileTimePoint(uint64 ticks);
	};
}