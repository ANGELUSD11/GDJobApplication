#pragma once

#include "Paper.hpp"

#include <Geode/Geode.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/ui/Toggler.hpp>

#include <string>

namespace job_application {

class PaperSection : public cocos2d::CCNode {
public:
    static constexpr float MARGIN = 18.f;

    static PaperSection* create(float width, float height, std::string const& id);

    float y(float fromTop) const;
    float left() const;
    float right() const;
    cocos2d::CCDrawNode* drawing() const;

    template <class T>
    T* place(T* node, float x, float top, cocos2d::CCPoint anchor = {0.f, .5f}) {
        return paper::place(this, node, {x, this->y(top)}, anchor);
    }

    cocos2d::CCLabelTTF* printed(std::string const& str, float x, float top, float size = 7.f, char const* font = "Arial");
    void band(std::string const& title, float top);
    geode::TextInput* field(
        float x1, float x2, float top, geode::CommonFilter filter, size_t maxChars,
        std::string placeholder = "", bool underline = true
    );
    geode::TextInput* textArea(float top, int lines, size_t maxChars, std::string placeholder);
    geode::Toggler* option(std::string const& label, float x, float top, geode::Toggler::ToggleCallback callback = nullptr);
    cocos2d::CCLabelTTF* redNote(float x, float top, float rotation = -5.f);
    void binderHole(float top);

protected:
    cocos2d::CCDrawNode* m_drawing = nullptr;

    bool init(float width, float height);
};

}
