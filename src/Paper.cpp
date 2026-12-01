#include "Paper.hpp"

#include <algorithm>
#include <cmath>
#include <ctime>

using namespace geode::prelude;

namespace job_application {

namespace paper {
    ccColor4F c4f(ccColor3B color, float alpha) {
        return {color.r / 255.f, color.g / 255.f, color.b / 255.f, alpha};
    }

    ccColor4B c4b(ccColor3B color, GLubyte alpha) {
        return {color.r, color.g, color.b, alpha};
    }

    CCLabelTTF* text(std::string const& str, char const* font, float size, ccColor3B color) {
        auto label = CCLabelTTF::create(str.empty() ? " " : str.c_str(), font, size);
        label->setColor(color);
        return label;
    }

    CCLabelTTF* paragraph(
        std::string const& str, char const* font, float size, float width, ccColor3B color, CCTextAlignment alignment
    ) {
        auto label = CCLabelTTF::create(
            str.empty() ? " " : str.c_str(), font, size, CCSize{width, 0.f}, alignment
        );
        label->setColor(color);
        return label;
    }

    void fillRect(CCDrawNode* draw, CCRect rect, ccColor4F color) {
        CCPoint verts[4] = {
            {rect.getMinX(), rect.getMinY()}, {rect.getMaxX(), rect.getMinY()},
            {rect.getMaxX(), rect.getMaxY()}, {rect.getMinX(), rect.getMaxY()},
        };
        draw->drawPolygon(verts, 4, color, 0.f, color);
    }

    void drawLine(CCDrawNode* draw, CCPoint from, CCPoint to, float thickness, ccColor4F color) {
        float dx = to.x - from.x;
        float dy = to.y - from.y;
        float length = std::sqrt(dx * dx + dy * dy);
        if (length <= 0.f) return;
        CCPoint normal{-dy / length * thickness / 2.f, dx / length * thickness / 2.f};
        CCPoint verts[4] = {from + normal, to + normal, to - normal, from - normal};
        draw->drawPolygon(verts, 4, color, 0.f, color);
    }

    void drawFrame(CCDrawNode* draw, CCRect rect, float thickness, ccColor4F color) {
        fillRect(draw, CCRect{rect.getMinX(), rect.getMinY(), rect.size.width, thickness}, color);
        fillRect(draw, CCRect{rect.getMinX(), rect.getMaxY() - thickness, rect.size.width, thickness}, color);
        fillRect(draw, CCRect{rect.getMinX(), rect.getMinY(), thickness, rect.size.height}, color);
        fillRect(draw, CCRect{rect.getMaxX() - thickness, rect.getMinY(), thickness, rect.size.height}, color);
    }

    void drawRing(CCDrawNode* draw, CCPoint center, float radius, float thickness, ccColor4F color, int segments) {
        constexpr float TAU = 6.2831853f;
        for (int i = 0; i < segments; ++i) {
            float a0 = TAU * i / segments;
            float a1 = TAU * (i + 1) / segments;
            drawLine(
                draw,
                center + CCPoint{std::cos(a0) * radius, std::sin(a0) * radius},
                center + CCPoint{std::cos(a1) * radius, std::sin(a1) * radius},
                thickness, color
            );
        }
    }

    void fillCircle(CCDrawNode* draw, CCPoint center, float radius, ccColor4F color) {
        constexpr int SIDES = 24;
        constexpr float TAU = 6.2831853f;
        CCPoint verts[SIDES];
        for (int i = 0; i < SIDES; ++i) {
            float angle = TAU * i / SIDES;
            verts[i] = center + CCPoint{std::cos(angle) * radius, std::sin(angle) * radius};
        }
        draw->drawPolygon(verts, SIDES, color, 0.f, color);
    }

    CCNode* checkbox(bool checked, ccColor3B ink) {
        constexpr float SIDE = 8.f;
        auto node = CCNode::create();
        node->setContentSize({SIDE, SIDE});

        auto draw = CCDrawNode::create();
        fillRect(draw, CCRect{0.f, 0.f, SIDE, SIDE}, c4f(BLACK));
        fillRect(draw, CCRect{.6f, .6f, SIDE - 1.2f, SIDE - 1.2f}, c4f(PAPER_WHITE));
        if (checked) {
            drawLine(draw, {1.3f, 1.5f}, {SIDE - 1.f, SIDE - 1.1f}, 1.1f, c4f(ink));
            drawLine(draw, {1.5f, SIDE - 1.f}, {SIDE - 1.3f, 1.2f}, 1.1f, c4f(ink));
        }
        node->addChild(draw);
        return node;
    }

    static CCNode* optionBody(std::string const& str, float size, bool checked) {
        auto label = text(str, "Arial", size);
        auto labelSize = label->getContentSize();
        float height = std::max(10.f, labelSize.height);

        auto node = CCNode::create();
        node->setContentSize({8.f + 4.f + labelSize.width, height});
        place(node, checkbox(checked), {0.f, height / 2.f});
        place(node, label, {12.f, height / 2.f});
        return node;
    }

    Toggler* option(std::string const& label, float size, Toggler::ToggleCallback callback) {
        auto toggler = Toggler::create(
            optionBody(label, size, false), optionBody(label, size, true), std::move(callback)
        );
        toggler->setAnimationType(Button::AnimationType::None);
        toggler->setSwallowTouches(false);
        toggler->setDragCancelDistance(8.f);
        return toggler;
    }

    CCNode* logo(float side) {
        auto node = CCNode::create();
        node->setContentSize({side, side});
        auto draw = CCDrawNode::create();
        float border = side * .13f;
        float inner = side * .3f;
        float core = inner + side * .1f;
        fillRect(draw, CCRect{0.f, 0.f, side, side}, c4f(BLACK));
        fillRect(draw, CCRect{border, border, side - 2 * border, side - 2 * border}, c4f({125, 255, 0}));
        fillRect(draw, CCRect{inner, inner, side - 2 * inner, side - 2 * inner}, c4f(BLACK));
        fillRect(draw, CCRect{core, core, side - 2 * core, side - 2 * core}, c4f({0, 255, 255}));
        node->addChild(draw);
        return node;
    }
}

namespace util {
    void playSound(char const* file) {
        FMODAudioEngine::sharedEngine()->playEffect(file);
    }

    std::string withThousands(int value) {
        auto str = std::to_string(value);
        for (int i = static_cast<int>(str.size()) - 3; i > 0; i -= 3) {
            str.insert(static_cast<size_t>(i), ",");
        }
        return str;
    }

    std::string today(bool longFormat) {
        static char const* const months[] = {
            "January", "February", "March", "April", "May", "June", "July",
            "August", "September", "October", "November", "December",
        };
        std::time_t now = std::time(nullptr);
        std::tm date{};
        localtime_s(&date, &now);
        if (longFormat) {
            return fmt::format("{} {}, {}", months[date.tm_mon], date.tm_mday, 1900 + date.tm_year);
        }
        return fmt::format("{:02}/{:02}/{}", date.tm_mon + 1, date.tm_mday, 1900 + date.tm_year);
    }
}

}
