#ifndef OPENMW_MWGUI_SUBTITLES_H
#define OPENMW_MWGUI_SUBTITLES_H

#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

namespace MWGui
{
    struct SubtitlePosition
    {
        int mX1, mX2, mY1, mY2;
    };

    struct SubtitleCue
    {
        int mStartMs, mEndMs;
        std::optional<SubtitlePosition> mPosition;
        std::string mText;
    };

    std::vector<SubtitleCue> readSubtitles(std::istream& stream);
    const SubtitleCue* subtitleAt(const std::vector<SubtitleCue>& cues, int timeMs);
}

#endif
