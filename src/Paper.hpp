#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Toggler.hpp>

#include <string>

namespace job_application {

namespace paper {
    inline constexpr cocos2d::ccColor3B PAPER_WHITE{252, 251, 246};
    inline constexpr cocos2d::ccColor3B BLACK{24, 24, 28};
    inline constexpr cocos2d::ccColor3B GRAY{105, 105, 112};
    inline constexpr cocos2d::ccColor3B LIGHT_GRAY{190, 190, 196};
    inline constexpr cocos2d::ccColor3B BLUE_INK{26, 56, 168};
    inline constexpr cocos2d::ccColor3B RED_INK{198, 26, 30};
    inline constexpr cocos2d::ccColor3B WHITE{255, 255, 255};

    cocos2d::ccColor4F c4f(cocos2d::ccColor3B color, float alpha = 1.f);
    cocos2d::ccColor4B c4b(cocos2d::ccColor3B color, GLubyte alpha = 255);

    cocos2d::CCLabelTTF* text(
        std::string const& str, char const* font, float size, cocos2d::ccColor3B color = BLACK
    );
    cocos2d::CCLabelTTF* paragraph(
        std::string const& str, char const* font, float size, float width,
        cocos2d::ccColor3B color = BLACK,
        cocos2d::CCTextAlignment alignment = cocos2d::kCCTextAlignmentLeft
    );

    template <class T>
    T* place(cocos2d::CCNode* parent, T* node, cocos2d::CCPoint pos, cocos2d::CCPoint anchor = {0.f, .5f}) {
        node->setAnchorPoint(anchor);
        node->setPosition(pos);
        parent->addChild(node);
        return node;
    }

    void fillRect(cocos2d::CCDrawNode* draw, cocos2d::CCRect rect, cocos2d::ccColor4F color);
    void drawLine(cocos2d::CCDrawNode* draw, cocos2d::CCPoint from, cocos2d::CCPoint to, float thickness, cocos2d::ccColor4F color);
    void drawFrame(cocos2d::CCDrawNode* draw, cocos2d::CCRect rect, float thickness, cocos2d::ccColor4F color);
    void drawRing(cocos2d::CCDrawNode* draw, cocos2d::CCPoint center, float radius, float thickness, cocos2d::ccColor4F color, int segments = 64);
    void fillCircle(cocos2d::CCDrawNode* draw, cocos2d::CCPoint center, float radius, cocos2d::ccColor4F color);

    cocos2d::CCNode* checkbox(bool checked, cocos2d::ccColor3B ink = BLUE_INK);
    geode::Toggler* option(std::string const& label, float size, geode::Toggler::ToggleCallback callback = nullptr);
    cocos2d::CCNode* logo(float side);
}

namespace util {
    void playSound(char const* file);
    std::string withThousands(int value);
    std::string today(bool longFormat);
}

}
