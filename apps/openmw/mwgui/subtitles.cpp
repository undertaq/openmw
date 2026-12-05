#include "subtitles.hpp"

#include <algorithm>
#include <charconv>
#include <iterator>
#include <sstream>
#include <string_view>

namespace MWGui
{
    namespace
    {
        bool readNumber(std::string_view token, int& result)
        {
            const char* end = token.data() + token.size();
            const auto [ptr, ec] = std::from_chars(token.data(), end, result);
            return ec == std::errc{} && ptr == end && token.front() != '-';
        }

        bool readTime(std::string_view token, int& timeMs)
        {
            if (token.size() != 12 || token[2] != ':' || token[5] != ':' || token[8] != ',')
                return false;
            int hours, minutes, seconds, millis;
            if (!readNumber(token.substr(0, 2), hours) || !readNumber(token.substr(3, 2), minutes)
                || !readNumber(token.substr(6, 2), seconds) || !readNumber(token.substr(9), millis) || minutes >= 60
                || seconds >= 60)
                return false;
            timeMs = ((hours * 60 + minutes) * 60 + seconds) * 1000 + millis;
            return true;
        }

        bool readCoordinate(std::istream& stream, std::string_view prefix, int& value)
        {
            std::string token;
            return stream >> token && token.starts_with(prefix)
                && readNumber(std::string_view(token).substr(prefix.size()), value);
        }

        std::optional<SubtitleCue> readTiming(const std::string& line)
        {
            std::istringstream stream(line);
            std::string start, arrow, end;
            SubtitleCue cue{};
            if (!(stream >> start >> arrow >> end) || arrow != "-->" || !readTime(start, cue.mStartMs)
                || !readTime(end, cue.mEndMs) || cue.mEndMs <= cue.mStartMs)
                return {};
            SubtitlePosition pos{};
            if (readCoordinate(stream, "X1:", pos.mX1) && readCoordinate(stream, "X2:", pos.mX2)
                && readCoordinate(stream, "Y1:", pos.mY1) && readCoordinate(stream, "Y2:", pos.mY2) && pos.mX1 < pos.mX2
                && pos.mY1 < pos.mY2)
                cue.mPosition = pos;
            return cue;
        }
    }

    std::vector<SubtitleCue> readSubtitles(std::istream& stream)
    {
        std::vector<SubtitleCue> cues;
        std::string line;
        bool firstLine = true;
        while (std::getline(stream, line))
        {
            if (firstLine && line.starts_with("\xEF\xBB\xBF"))
                line.erase(0, 3);
            firstLine = false;
            if (line.find_first_not_of(" \t\r") == std::string::npos)
                continue;
            // A sequence number may precede the timing line.
            if (line.find_first_not_of("0123456789 \t\r") == std::string::npos && !std::getline(stream, line))
                break;
            if (line.find_first_not_of(" \t\r") == std::string::npos)
                continue;
            auto cue = readTiming(line);
            while (std::getline(stream, line) && line.find_first_not_of(" \t\r") != std::string::npos)
            {
                if (!cue)
                    continue;
                if (line.ends_with('\r'))
                    line.pop_back();
                if (!cue->mText.empty())
                    cue->mText.push_back('\n');
                cue->mText += line;
            }
            if (cue && !cue->mText.empty())
                cues.push_back(std::move(*cue));
        }
        std::stable_sort(cues.begin(), cues.end(),
            [](const SubtitleCue& lhs, const SubtitleCue& rhs) { return lhs.mStartMs < rhs.mStartMs; });
        return cues;
    }

    const SubtitleCue* subtitleAt(const std::vector<SubtitleCue>& cues, int timeMs)
    {
        const auto end = std::upper_bound(
            cues.begin(), cues.end(), timeMs, [](int time, const SubtitleCue& cue) { return time < cue.mStartMs; });
        for (auto it = std::make_reverse_iterator(end); it != cues.rend(); ++it)
            if (timeMs < it->mEndMs)
                return &*it;
        return nullptr;
    }
}
