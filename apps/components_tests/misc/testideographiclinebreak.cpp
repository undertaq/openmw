#include <gtest/gtest.h>

#include <components/misc/ideographiclinebreak.hpp>

TEST(IdeographicLineBreak, allowsBoundariesAroundHanButKeepsLatinWordsTogether)
{
    EXPECT_TRUE(Misc::canBreakAtIdeograph(U'對', U'話'));
    EXPECT_TRUE(Misc::canBreakAtIdeograph(U'对', U'话'));
    EXPECT_TRUE(Misc::canBreakAtIdeograph(U'人', U'F'));
    EXPECT_TRUE(Misc::canBreakAtIdeograph(U'h', U'人'));
    EXPECT_FALSE(Misc::canBreakAtIdeograph(U'F', U'a'));
}

TEST(IdeographicLineBreak, keepsPunctuationAndModifiersWithTheirText)
{
    EXPECT_FALSE(Misc::canBreakAtIdeograph(U'「', U'人'));
    EXPECT_FALSE(Misc::canBreakAtIdeograph(U'人', U'」'));
    EXPECT_FALSE(Misc::canBreakAtIdeograph(U'人', U'，'));
    EXPECT_TRUE(Misc::canBreakAtIdeograph(U'。', U'人'));
    EXPECT_FALSE(Misc::canBreakAtIdeograph(U'人', U'\uFE00'));
    EXPECT_FALSE(Misc::canBreakAtIdeograph(U'\u00A0', U'人'));
}
