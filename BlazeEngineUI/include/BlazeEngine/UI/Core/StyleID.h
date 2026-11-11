#pragma once

namespace Blaze::UI
{
    class StyleID
    {
    public:
        constexpr StyleID() : id(0) { }
        template<uintMem N>
        constexpr StyleID(const char (&string)[N]) noexcept;
        constexpr StyleID(StringView string) noexcept;

        constexpr operator uint64() const;

        constexpr uint64 Hash() const { return id; }

        bool operator==(const StyleID&) const = default;
    private:
        uint64 id;

        static constexpr uint64_t Hash64(StringView string) noexcept;
    };


    template<uintMem N>
    inline constexpr StyleID::StyleID(const char(&string)[N]) noexcept
        : StyleID(StringView(string))
    {
    }
    constexpr StyleID::StyleID(StringView string) noexcept
        : id(Hash64(string))
    {
    }

    constexpr StyleID::operator uint64() const
    {
	    return id;
    }

    constexpr uint64_t StyleID::Hash64(StringView string) noexcept
    {
	    constexpr uint64_t Prime64 = 0x100000001B3;
	    constexpr uint64_t Offset64 = 0xCBF29CE484222325;

	    uint64_t hash = Offset64;
	    for (const char c : string)
	    {
		    hash ^= static_cast<uint8_t>(c);
		    hash *= Prime64;
	    }
	    return hash;
    }
}
