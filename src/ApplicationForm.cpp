#include "FormLayout.hpp"
#include "JobApplication.hpp"
#include "Paper.hpp"
#include "PaperSection.hpp"

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace job_application {

using namespace form_layout;

namespace {
    constexpr float FRAME_WIDTH = PAPER_WIDTH + 22.f;
    constexpr float SCALE = .84f;
    constexpr int ESCAPE_ACTION_TAG = 0x50FA;

    std::string textOf(TextInput* input) {
        return utils::string::trim(std::string(input->getString()));
    }

    int numberOf(TextInput* input) {
        return utils::numFromString<int>(textOf(input)).unwrapOr(-1);
    }
}

ApplicationPopup* ApplicationPopup::create() {
    auto ret = new ApplicationPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool ApplicationPopup::init() {
    if (!Popup::init(FRAME_WIDTH * SCALE, VIEW_HEIGHT * SCALE + 6.f)) return false;
    this->setID("application-popup"_spr);
    m_bgSprite->setVisible(false);

    auto container = CCNode::create();
    container->setID("paper-container"_spr);
    container->setContentSize({FRAME_WIDTH, VIEW_HEIGHT});
    container->setScale(SCALE);
    m_mainLayer->addChildAtPosition(container, Anchor::Center, {0.f, 0.f}, {.5f, .5f});

    auto shadow = CCLayerColor::create({0, 0, 0, 120}, PAPER_WIDTH, VIEW_HEIGHT);
    shadow->ignoreAnchorPointForPosition(false);
    container->addChildAtPosition(shadow, Anchor::Left, {PAPER_WIDTH / 2.f + 4.f, -4.f}, {.5f, .5f});

    m_scroll = ScrollLayer::create(CCSize{PAPER_WIDTH, VIEW_HEIGHT});
    m_scroll->setID("paper-scroll"_spr);
    container->addChildAtPosition(m_scroll, Anchor::Left, {PAPER_WIDTH / 2.f, 0.f}, {.5f, .5f});

    auto content = m_scroll->m_contentLayer;
    content->setLayout(
        ColumnLayout::create()
            ->setAxisReverse(true)
            ->setAxisAlignment(AxisAlignment::End)
            ->setAutoGrowAxis(VIEW_HEIGHT)
            ->setAutoScale(false)
            ->setGap(0.f)
    );
    content->addChild(this->createHeader());
    content->addChild(this->createPersonalInfo());
    content->addChild(this->createEducation());
    content->addChild(this->createSalary());
    content->addChild(this->createQuestions());
    content->addChild(this->createStatement());
    content->addChild(this->createHRSection());
    content->addChild(this->createFooter());
    content->updateLayout();
    m_scroll->scrollToTop();

    container->addChildAtPosition(Scrollbar::create(m_scroll), Anchor::Right, {-6.f, 0.f});
    return true;
}

void ApplicationPopup::sign() {
    auto name = textOf(m_nameInput);
    if (name.empty()) {
        m_signatureNote->setString("Write your name first, genius");
        return;
    }

    if (m_signature) m_signature->removeFromParent();
    m_signature = paper::text(name, "Segoe Script", 12.f, paper::BLUE_INK);
    float width = m_signature->getContentSize().width;
    float scale = width > 0.f ? std::min(1.f, (RIGHT - SIGNATURE_LINE_START - 6.f) / width) : 1.f;
    m_signature->setRotation(-4.f);
    m_statementSection->place(m_signature, (SIGNATURE_LINE_START + RIGHT) / 2.f, SIGNATURE_TOP, {.5f, .5f});
    m_signature->setScale(0.f);
    m_signature->runAction(CCEaseBackOut::create(CCScaleTo::create(.3f, scale)));

    m_signatureHint->setVisible(false);
    m_signatureNote->setString(" ");
}

bool ApplicationPopup::validate() {
    if (textOf(m_nameInput).empty()) {
        m_scroll->scrollToTop();
        createQuickPopup(
            "Missing name",
            "How are we supposed to <cr>reject</c> you if we don't even know your name?\n"
            "Fill in section <cy>1. Personal information</c>.",
            "OK", nullptr, nullptr
        );
        return false;
    }

    if (!std::ranges::all_of(m_statementToggles, [](Toggler* toggle) { return toggle->isToggled(); })) {
        m_scroll->scrollToFromTop(400.f);
        createQuickPopup(
            "Accept EVERYTHING",
            "You must check <cr>ALL</c> the boxes in the <cy>sworn statement</c>.\n"
            "Yes, including the 25 hours a day one.",
            "Fine...", nullptr, nullptr
        );
        return false;
    }

    if (!m_signature) {
        m_scroll->scrollToFromTop(400.f);
        m_signatureNote->setString("Your signature is missing!!");
        createQuickPopup(
            "Missing signature",
            "An unsigned application isn't worth the paper it's written on.\n"
            "Tap the <cy>Applicant's signature</c> line.",
            "OK", nullptr, nullptr
        );
        return false;
    }
    return true;
}

bool ApplicationPopup::dodgeClick() {
    static char const* const messages[] = {
        "Oops! The button moved.",
        "Almost... try again!",
        "Fine, fine. I'll stay still.",
    };
    if (m_escapes >= 3) return false;

    m_submitNote->setString(messages[m_escapes]);
    util::playSound(fmt::format("grunt0{}.ogg", utils::random::generate(1, 4)).c_str());

    CCPoint target{PAPER_WIDTH / 2.f, m_footerSection->y(SUBMIT_BUTTON_TOP)};
    if (m_escapes < 2) {
        float x;
        do {
            x = utils::random::generate(90.f, 290.f);
        } while (std::abs(x - m_submitButton->getPositionX()) < 60.f);
        target = CCPoint{x, m_footerSection->y(utils::random::generate(6.f, 36.f))};
    }
    m_escapes++;

    m_submitButton->stopActionByTag(ESCAPE_ACTION_TAG);
    auto move = CCEaseBackOut::create(CCMoveTo::create(.25f, target));
    move->setTag(ESCAPE_ACTION_TAG);
    m_submitButton->runAction(move);
    return true;
}

void ApplicationPopup::onSubmit() {
    if (!this->validate() || this->dodgeClick()) return;

    util::playSound("playSound_01.ogg");
    auto data = this->collectData();

    Ref<ApplicationPopup> self = this;
    this->onClose(nullptr);
    if (auto processing = ProcessingPopup::create(std::move(data))) {
        processing->show();
    }
}

ApplicationData ApplicationPopup::collectData() {
    ApplicationData data;
    data.name = textOf(m_nameInput);
    data.age = numberOf(m_ageInput);
    data.gdUsername = textOf(m_usernameInput);

    data.wantsSpikeJumper = m_spikeJumperToggle->isToggled();
    data.wantsDemonVerifier = m_demonVerifierToggle->isToggled();
    data.wantsIntern = m_internToggle->isToggled();

    data.beatStereoMadness = m_stereoMadnessToggle->isToggled();
    data.beatExtremeDemon = m_extremeDemonToggle->isToggled();
    data.yearsOfExperience = numberOf(m_experienceInput);
    data.previousCompany = textOf(m_companyInput);
    data.previousPosition = textOf(m_positionInput);
    data.reasonForLeaving = textOf(m_reasonInput);

    data.salary = numberOf(m_salaryInput);
    data.hasAvailability = std::ranges::any_of(m_availabilityToggles, [](Toggler* toggle) { return toggle->isToggled(); });
    data.speaksSpikeLanguage = m_spikeLanguageToggle->isToggled();

    data.whyWorkHere = textOf(m_whyInput);
    data.fiveYears = textOf(m_fiveYearsInput);
    return data;
}

}
