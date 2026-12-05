#include <apps/openmw/mwgui/subtitles.hpp>

#include <gtest/gtest.h>

#include <sstream>

namespace MWGui
{
    TEST(MovieSubtitles, readsMultilineUtf8CuesAndNativeFrameCoordinates)
    {
        std::istringstream input(
            "\xEF\xBB\xBF"
            "1\r\n00:01:02,125 --> 00:01:04,500 X1:12 X2:1910 Y1:920 Y2:1060\r\n"
            "繁體與简体\r\nsecond line\r\n\r\n"
            "2\r\n00:01:05,000 --> 00:01:08,321\r\n#ffffff");
        const auto cues = readSubtitles(input);
        ASSERT_EQ(cues.size(), 2u);
        EXPECT_EQ(cues[0].mStartMs, 62125);
        EXPECT_EQ(cues[0].mEndMs, 64500);
        EXPECT_EQ(cues[0].mText, "繁體與简体\nsecond line");
        ASSERT_TRUE(cues[0].mPosition);
        EXPECT_EQ(cues[0].mPosition->mX1, 12);
        EXPECT_EQ(cues[0].mPosition->mX2, 1910);
        EXPECT_EQ(cues[0].mPosition->mY1, 920);
        EXPECT_EQ(cues[0].mPosition->mY2, 1060);
        EXPECT_EQ(cues[1].mEndMs, 68321);
        EXPECT_EQ(cues[1].mText, "#ffffff");
        EXPECT_FALSE(cues[1].mPosition);
    }

    TEST(MovieSubtitles, skipsMalformedBlocksAndFallsBackForMalformedCoordinates)
    {
        std::istringstream input(
            "1\n00:00:00,100 --> 00:00:00,001\nreversed\n\n"
            "2\n00:60:00,000 --> 01:01:00,000\ninvalid\n\n"
            "3\nnot a timing line\ninvalid\n\n"
            "4\n00:00:08,000 --> 00:00:09,200\n\n"
            "5\n00:00:09,200 --> 00:00:10,100 X1:200 X2:15 Y1:0 Y2:30\nvalid\n");
        const auto cues = readSubtitles(input);
        ASSERT_EQ(cues.size(), 1u);
        EXPECT_EQ(cues[0].mText, "valid");
        EXPECT_FALSE(cues[0].mPosition);
    }

    TEST(MovieSubtitles, selectsFrameAcrossBoundariesGapsAndOverlappingCues)
    {
        std::istringstream input(
            "2\n00:00:01,200 --> 00:00:01,600\nnew\n\n"
            "1\n00:00:01,000 --> 00:00:02,000\nold\n");
        const auto cues = readSubtitles(input);
        ASSERT_EQ(cues.size(), 2u);
        EXPECT_EQ(subtitleAt(cues, 999), nullptr);
        EXPECT_EQ(subtitleAt(cues, 1000), &cues[0]);
        EXPECT_EQ(subtitleAt(cues, 1200), &cues[1]);
        EXPECT_EQ(subtitleAt(cues, 1600), &cues[0]);
        EXPECT_EQ(subtitleAt(cues, 2000), nullptr);
    }
}
