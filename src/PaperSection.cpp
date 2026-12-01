#include "PaperSection.hpp"

using namespace geode::prelude;

namespace job_application {

namespace {
    void applyInkStyle(TextInput* input) {
        input->hideBG();
        input->setPadding({2.f, 1.f});
        input->setFontScale(.5f);
        input->setPlaceholderScale(.42f);
        input->setTextColor(paper::c4b(paper::BLUE_INK));
        input->setPlaceholderColor({178, 178, 184, 255});
        input->setCaretColor(paper::c4b(paper::BLUE_INK));
        input->setSelectionColor({120, 150, 255, 90});
    }
}

PaperSection* PaperSection::create(float width, float height, std::string const& id) {
    auto ret = new PaperSection();
    if (ret->init(width, height)) {
        ret->setID(id);
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool PaperSection::init(float width, float height) {
    if (!CCNode::init()) return false;
    this->setContentSize({width, height});

    auto sheet = CCLayerColor::create(paper::c4b(paper::PAPER_WHITE), width, height);
    this->addChild(sheet, -2);

    m_drawing = CCDrawNode::create();
    this->addChild(m_drawing, -1);
    return true;
}

float PaperSection::y(float fromTop) const {
    return this->getContentHeight() - fromTop;
}

float PaperSection::left() const {
    return MARGIN;
}

float PaperSection::right() const {
    return this->getContentWidth() - MARGIN;
}

CCDrawNode* PaperSection::drawing() const {
    return m_drawing;
}

CCLabelTTF* PaperSection::printed(std::string const& str, float x, float top, float size, char const* font) {
    return this->place(paper::text(str, font, size), x, top);
}

void PaperSection::band(std::string const& title, float top) {
    auto background = CCLayerColor::create({38, 38, 44, 255}, this->right() - this->left(), 11.f);
    background->setPosition({this->left(), this->y(top) - 5.5f});
    this->addChild(background);
    this->place(paper::text(title, "Arial Black", 6.6f, paper::WHITE), this->left() + 4.f, top);
}

TextInput* PaperSection::field(
    float x1, float x2, float top, CommonFilter filter, size_t maxChars, std::string placeholder, bool underline
) {
    if (underline) {
        paper::drawLine(m_drawing, {x1, this->y(top) - 5.f}, {x2, this->y(top) - 5.f}, .55f, paper::c4f(paper::BLACK, .85f));
    }
    auto input = TextInput::create(CCSize{x2 - x1, 13.f}, std::move(placeholder), "chatFont.fnt");
    applyInkStyle(input);
    input->setCommonFilter(filter);
    input->setMaxCharCount(maxChars);
    return this->place(input, (x1 + x2) / 2.f, top, {.5f, .5f});
}

TextInput* PaperSection::textArea(float top, int lines, size_t maxChars, std::string placeholder) {
    constexpr float LINE_HEIGHT = 15.f;
    for (int i = 1; i <= lines; ++i) {
        float lineY = this->y(top + i * LINE_HEIGHT);
        paper::drawLine(m_drawing, {this->left(), lineY}, {this->right(), lineY}, .45f, paper::c4f(paper::LIGHT_GRAY));
    }
    auto input = TextInput::createMultiline(
        CCSize{this->right() - this->left(), lines * LINE_HEIGHT}, std::move(placeholder), "chatFont.fnt"
    );
    applyInkStyle(input);
    input->setCommonFilter(CommonFilter::Text);
    input->setMaxCharCount(maxChars);
    return this->place(input, (this->left() + this->right()) / 2.f, top + lines * LINE_HEIGHT / 2.f + 1.f, {.5f, .5f});
}

Toggler* PaperSection::option(std::string const& label, float x, float top, Toggler::ToggleCallback callback) {
    return this->place(paper::option(label, 7.f, std::move(callback)), x, top);
}

CCLabelTTF* PaperSection::redNote(float x, float top, float rotation) {
    auto note = paper::text(" ", "Segoe Print", 7.f, paper::RED_INK);
    note->setRotation(rotation);
    return this->place(note, x, top);
}

void PaperSection::binderHole(float top) {
    paper::fillCircle(m_drawing, {8.f, this->y(top)}, 3.f, paper::c4f({70, 70, 78}));
}

}
