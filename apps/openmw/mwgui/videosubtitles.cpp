#include "videosubtitles.hpp"

#include "videowidget.hpp"

#include <MyGUI_FontManager.h>
#include <MyGUI_Gui.h>
#include <MyGUI_ResourceTrueTypeFont.h>
#include <MyGUI_TextBox.h>
#include <MyGUI_TextIterator.h>

#include <components/debug/debuglog.hpp>
#include <components/vfs/manager.hpp>

#include <algorithm>
#include <cmath>

namespace MWGui
{
    namespace
    {
        MyGUI::IntCoord getCover(const SubtitleCue& cue, MyGUI::IntSize view, MyGUI::IntSize source)
        {
            if (cue.mPosition)
            {
                const SubtitlePosition& pos = *cue.mPosition;
                // Round outwards so a fractional pixel never exposes part of the baked caption.
                const double sx = static_cast<double>(view.width) / source.width;
                const double sy = static_cast<double>(view.height) / source.height;
                const int left = static_cast<int>(std::floor(std::min(pos.mX1, source.width) * sx));
                const int right = static_cast<int>(std::ceil(std::min(pos.mX2, source.width) * sx));
                const int top = static_cast<int>(std::floor(std::min(pos.mY1, source.height) * sy));
                const int bottom = static_cast<int>(std::ceil(std::min(pos.mY2, source.height) * sy));
                if (right > left && bottom > top)
                    return { left, top, right - left, bottom - top };
            }
            const int top = view.height * 4 / 5;
            return { 0, top, view.width, view.height - top };
        }

        // MyGUI wraps only at spaces or tabs. Break an oversized uninterrupted run (e.g. Chinese)
        // at a code point boundary, leaving its usual word wrapping and explicit line breaks intact.
        MyGUI::UString wrapLongRuns(const MyGUI::UString& text, const MyGUI::IFont& font, int height, int maxWidth)
        {
            const float scale = static_cast<float>(height) / font.getDefaultHeight();
            float runWidth = 0;
            MyGUI::UString::utf32string result;
            for (const auto c : text.asUTF32())
            {
                if (c == ' ' || c == '\t' || c == '\n')
                    runWidth = 0;
                else if (const MyGUI::GlyphInfo* glyph = font.getGlyphInfo(c))
                {
                    const float advance = (glyph->bearingX + glyph->advance) * scale;
                    if (runWidth > 0 && runWidth + advance > maxWidth)
                    {
                        result.push_back('\n');
                        runWidth = 0;
                    }
                    runWidth += advance;
                }
                result.push_back(c);
            }
            return MyGUI::TextIterator::toTagsString(MyGUI::UString(result));
        }
    }

    VideoSubtitles::VideoSubtitles(VideoWidget& video, const VFS::Manager& vfs, std::string_view videoPath)
        : mVideo(video)
    {
        VFS::Path::Normalized path(videoPath);
        constexpr VFS::Path::ExtensionView extension("srt");
        if (!path.changeExtension(extension))
            path.append(extension);
        try
        {
            if (auto stream = vfs.find(path))
                mCues = readSubtitles(*stream);
        }
        catch (const std::exception& e)
        {
            Log(Debug::Warning) << "Failed to read movie subtitles " << path << ": " << e.what();
        }
        if (mCues.empty())
            return;

        const auto& fonts = MyGUI::FontManager::getInstance();
        mFont = fonts.getByName("DefaultFont");
        if (!mFont || !mFont->isType<MyGUI::ResourceTrueTypeFont>())
            mFont = fonts.getByName("MonoFont");
        if (!mFont || mFont->getDefaultHeight() <= 0)
            return;
        mCover = mVideo.createWidget<MyGUI::Widget>("FullBlackBG", {}, MyGUI::Align::Default);
        mCover->setVisible(false);
        mCover->setNeedMouseFocus(false);
        mText = mCover->createWidget<MyGUI::TextBox>("NormalText", {}, MyGUI::Align::Default);
        mText->setNeedMouseFocus(false);
        mText->setFontName(mFont->getResourceName());
        mText->setTextAlign(MyGUI::Align::Center);
        mText->setTextColour(MyGUI::Colour::White);
        mText->getSubWidgetText()->setWordWrap(true);
    }

    VideoSubtitles::~VideoSubtitles()
    {
        if (mCover)
            MyGUI::Gui::getInstance().destroyWidget(mCover);
    }

    void VideoSubtitles::update(double frameTime)
    {
        if (!mCover)
            return;
        const MyGUI::IntSize source(mVideo.getVideoWidth(), mVideo.getVideoHeight());
        const MyGUI::IntSize view = mVideo.getSize();
        const SubtitleCue* cue = nullptr;
        if (source.width > 0 && source.height > 0 && view.width > 0 && view.height > 0)
            cue = subtitleAt(mCues, static_cast<int>(std::lround(frameTime * 1000)));
        if (cue == mCurrent && view == mSize)
            return;
        mCurrent = cue;
        mSize = view;
        if (!cue)
        {
            mCover->setVisible(false);
            return;
        }
        const auto box = getCover(*cue, view, source);
        mCover->setCoord(box);
        const int paddingX = std::min(box.width / 16, view.height / 80);
        const int paddingY = std::min(box.height / 12, view.height / 160);
        mText->setCoord(paddingX, paddingY, box.width - 2 * paddingX, box.height - 2 * paddingY);
        try
        {
            const MyGUI::UString caption(cue->mText);
            int height = std::max(1, std::min(view.height / 20, mText->getHeight()));
            for (;;)
            {
                mText->setFontHeight(height);
                mText->setCaption(wrapLongRuns(caption, *mFont, height, mText->getWidth()));
                const auto size = mText->getTextSize();
                if ((size.width <= mText->getWidth() && size.height <= mText->getHeight()) || height == 1)
                    break;
                --height;
            }
            mCover->setVisible(true);
        }
        catch (const MyGUI::UString::invalid_data& e)
        {
            Log(Debug::Warning) << "Invalid UTF-8 in movie subtitle at " << cue->mStartMs << " ms: " << e.what();
            mCover->setVisible(false);
        }
    }
}
