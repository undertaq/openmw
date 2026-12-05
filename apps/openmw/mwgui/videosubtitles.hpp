#ifndef OPENMW_MWGUI_VIDEOSUBTITLES_H
#define OPENMW_MWGUI_VIDEOSUBTITLES_H

#include "subtitles.hpp"

#include <MyGUI_Types.h>

#include <string_view>

namespace MyGUI
{
    class IFont;
    class TextBox;
    class Widget;
}

namespace VFS
{
    class Manager;
}

namespace MWGui
{
    class VideoWidget;

    /// Scoped to a single foreground movie on the GUI thread.
    class VideoSubtitles
    {
    public:
        VideoSubtitles(VideoWidget& video, const VFS::Manager& vfs, std::string_view videoPath);
        ~VideoSubtitles();
        VideoSubtitles(const VideoSubtitles&) = delete;
        VideoSubtitles& operator=(const VideoSubtitles&) = delete;

        void update(double frameTime);

    private:
        VideoWidget& mVideo;
        std::vector<SubtitleCue> mCues;
        const MyGUI::IFont* mFont = nullptr;
        MyGUI::Widget* mCover = nullptr;
        MyGUI::TextBox* mText = nullptr;
        const SubtitleCue* mCurrent = nullptr;
        MyGUI::IntSize mSize;
    };
}

#endif
