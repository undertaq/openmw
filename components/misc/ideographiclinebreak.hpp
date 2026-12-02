#ifndef OPENMW_COMPONENTS_MISC_IDEOGRAPHICLINEBREAK_HPP
#define OPENMW_COMPONENTS_MISC_IDEOGRAPHICLINEBREAK_HPP

#include <unicode/uchar.h>

namespace Misc
{
    // Additional word boundaries for renderers that normally wrap at spaces.
    inline bool canBreakAtIdeograph(char32_t left, char32_t right)
    {
        if (left < 0x3000 && right < 0x3000)
            return false;
        const auto before = u_getIntPropertyValue(left, UCHAR_LINE_BREAK);
        const auto after = u_getIntPropertyValue(right, UCHAR_LINE_BREAK);
        if (before != U_LB_IDEOGRAPHIC && after != U_LB_IDEOGRAPHIC)
            return false;
        if (before == U_LB_OPEN_PUNCTUATION || before == U_LB_GLUE || before == U_LB_WORD_JOINER || before == U_LB_ZWJ
            || u_charType(left) == U_INITIAL_PUNCTUATION)
            return false;
        switch (after)
        {
            case U_LB_CLOSE_PUNCTUATION:
            case U_LB_CLOSE_PARENTHESIS:
            case U_LB_EXCLAMATION:
            case U_LB_INFIX_NUMERIC:
            case U_LB_NONSTARTER:
            case U_LB_COMBINING_MARK:
            case U_LB_GLUE:
            case U_LB_WORD_JOINER:
            case U_LB_ZWJ:
                return false;
            default:
                return u_charType(right) != U_FINAL_PUNCTUATION;
        }
    }
}

#endif
