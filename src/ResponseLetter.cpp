#include "JobApplication.hpp"
#include "Paper.hpp"

using namespace geode::prelude;

namespace job_application {

namespace {
    bool containsIgnoringCase(std::string const& text, std::string_view word) {
        return utils::string::contains(utils::string::toLower(text), word);
    }

    std::vector<std::string> const& genericReasons() {
        static std::vector<std::string> const reasons = {
            "The position already went to the boss's nephew.",
            "You died at 99% of the interview.",
            "Your resume wasn't in .gmd format.",
            "Our AI screening tool mistook you for a Spider.",
            "You are overqualified and underqualified at the same time.",
            "Your signature was not synced to the music.",
            "The boss rolled a die and it said \"no\".",
            "You used Comic Sans on your resume. Unforgivable.",
            "We were looking for someone with a smaller hitbox.",
            "Your application landed on a spike and had no checkpoint.",
            "You submitted your application with too much input lag.",
            "The job requires flying in ship mode, and you can't fly.",
            "The coffee stain on your application was ours, but still.",
        };
        return reasons;
    }

    std::string rejectionReason(ApplicationData const& data) {
        std::vector<std::string> reasons;

        if (data.age < 0) {
            reasons.push_back("You didn't state your age. Are you an immortal cube?");
        }
        else if (data.age < 13) {
            reasons.push_back(fmt::format(
                "You are {} years old. Come back when you can beat Theory of Everything 2 without crying.", data.age
            ));
        }
        else if (data.age > 99) {
            reasons.push_back(fmt::format(
                "You are {} years old. We suspect you've spent all that time waiting for 2.3.", data.age
            ));
        }

        if (!data.wantsSpikeJumper && !data.wantsDemonVerifier && !data.wantsIntern) {
            reasons.push_back("You didn't check any position. Did you just come for the coffee?");
        }
        if (data.wantsIntern && data.salary > 0) {
            reasons.push_back(fmt::format(
                "You checked \"Intern (unpaid)\" and then asked for {} orbs. Make up your mind.",
                util::withThousands(data.salary)
            ));
        }

        if (data.yearsOfExperience < 0) {
            reasons.push_back("You left your years of experience blank. We'll take that as zero.");
        }
        else if (data.yearsOfExperience < 10) {
            reasons.push_back(fmt::format(
                "You don't meet the 10-year minimum of experience in GD 2.3 (you wrote {}).", data.yearsOfExperience
            ));
        }
        else {
            reasons.push_back(fmt::format(
                "You claim {} years of experience in GD 2.3, a version that doesn't exist yet. "
                "Lying on your resume is not cool.", data.yearsOfExperience
            ));
        }

        if (containsIgnoringCase(data.previousCompany, "robtop")) {
            reasons.push_back("You worked at RobTop Games and there's still no 2.3. That doesn't help.");
        }
        else if (!data.previousCompany.empty() && !data.reasonForLeaving.empty()) {
            reasons.push_back(fmt::format(
                "You left {} because of \"{}\". We fear the same would happen here.",
                data.previousCompany, data.reasonForLeaving
            ));
        }

        if (data.salary == 0) {
            reasons.push_back("You agreed to work for free. Our 400 interns already do that.");
        }
        else if (data.salary >= 500000) {
            reasons.push_back(fmt::format(
                "You asked for {} orbs a month. Not even if we emptied every chest in the game.",
                util::withThousands(data.salary)
            ));
        }

        if (!data.beatStereoMadness) {
            reasons.push_back("You didn't check \"Beat Stereo Madness\". Literally the first level.");
        }
        if (data.beatExtremeDemon) {
            reasons.push_back("You claim to have beaten an Extreme Demon without noclip. Our lie detector exploded.");
        }
        if (!data.hasAvailability) {
            reasons.push_back("You didn't check any availability. We're not available for you either.");
        }
        if (data.speaksSpikeLanguage) {
            reasons.push_back("You speak the language of spikes. We asked them about you and they said no.");
        }
        if (data.whyWorkHere.empty()) {
            reasons.push_back("You didn't explain why you want to work here. We don't know either.");
        }
        if (data.fiveYears.empty()) {
            reasons.push_back("You left \"Where do you see yourself in 5 years?\" blank. Just like your future at this company.");
        }
        if (containsIgnoringCase(data.gdUsername, "xx")) {
            reasons.push_back("Your GD username contains \"xX\". Company policy, sorry.");
        }

        if (!reasons.empty() && utils::random::chance(.8)) {
            return utils::random::choice(reasons);
        }
        return utils::random::choice(genericReasons());
    }

    std::string postscript(std::string const& reason) {
        auto const& reasons = genericReasons();
        for (int attempt = 0; attempt < 10; ++attempt) {
            auto const& candidate = utils::random::choice(reasons);
            if (candidate != reason) return candidate;
        }
        return reasons.front();
    }
}

ProcessingPopup* ProcessingPopup::create(ApplicationData data) {
    auto ret = new ProcessingPopup();
    if (ret->init(std::move(data))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool ProcessingPopup::init(ApplicationData data) {
    if (!Popup::init(300.f, 140.f)) return false;
    this->setID("processing-popup"_spr);
    m_data = std::move(data);

    this->setTitle("Processing application...");
    m_closeBtn->setVisible(false);
    m_closeBtn->setEnabled(false);

    auto spinner = LoadingSpinner::create(34.f);
    m_mainLayer->addChildAtPosition(spinner, Anchor::Center, {-112.f, -12.f});

    m_message = Label::create(" ", "chatFont.fnt");
    m_message->setScale(.75f);
    m_mainLayer->addChildAtPosition(m_message, Anchor::Center, {-84.f, -12.f}, {0.f, .5f});

    static std::vector<std::string> const messages = {
        "Stapling your application...",
        "Faxing it over...",
        "Consulting RobTop...",
        "Waiting for 2.3...",
        "Running it through the shredder...",
        "Making a fair decision...",
    };

    auto actions = CCArray::create();
    for (auto const& message : messages) {
        actions->addObject(CallFuncExt::create([this, message] {
            m_message->setText(message);
        }));
        actions->addObject(CCDelayTime::create(.65f));
    }
    actions->addObject(CallFuncExt::create([this] { this->finish(); }));
    this->runAction(CCSequence::create(actions));

    return true;
}

void ProcessingPopup::finish() {
    Ref<ProcessingPopup> self = this;
    auto data = m_data;
    this->onClose(nullptr);
    if (auto letter = ResponseLetterPopup::create(data)) {
        letter->show();
    }
}

ResponseLetterPopup* ResponseLetterPopup::create(ApplicationData const& data) {
    auto ret = new ResponseLetterPopup();
    if (ret->init(data)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool ResponseLetterPopup::init(ApplicationData const& data) {
    constexpr float SHEET_W = 300.f;
    constexpr float SHEET_H = 292.f;
    constexpr float SCALE = .86f;
    if (!Popup::init(440.f * SCALE, 300.f * SCALE)) return false;
    this->setID("response-letter-popup"_spr);
    m_bgSprite->setVisible(false);

    auto container = CCNode::create();
    container->setContentSize({440.f, 300.f});
    container->setScale(SCALE);
    m_mainLayer->addChildAtPosition(container, Anchor::Center, {0.f, 0.f}, {.5f, .5f});

    auto mod = Mod::get();
    int fileNumber = mod->getSavedValue<int>("file-number", 0) + 1;
    mod->setSavedValue<int>("file-number", fileNumber);
    int rejections = mod->getSavedValue<int>("rejections", 0);

    bool isRobTop = containsIgnoringCase(data.name, "robtop");
    bool hired = !isRobTop && utils::random::chance(.03);

    std::string body;
    char const* stampText;
    ccColor3B stampColor;
    char const* soundEffect;
    char const* exitButtonText;

    if (isRobTop) {
        stampText = "DENIED";
        stampColor = paper::RED_INK;
        soundEffect = "explode_11.ogg";
        exitButtonText = "Go back";
        body =
            "Dear RobTop,\n\n"
            "You already have a job. Specifically, finishing update 2.3.\n\n"
            "Please close this form and go back to the editor immediately.\n\n"
            "Sincerely,";
    }
    else if (hired) {
        stampText = "HIRED";
        stampColor = {30, 150, 50};
        soundEffect = "achievement_01.ogg";
        exitButtonText = "Celebrate";
        body = fmt::format(
            "Dear {},\n\n"
            "Against all odds, we are pleased to inform you that you have been HIRED "
            "as a Spike Intern.\n\n"
            "Salary: 3 orbs and a pat on the back.\n"
            "Schedule: 25 hours a day, 8 days a week.\n"
            "Start date: yesterday.\n\n"
            "Please report to Stereo Madness. Don't be late.\n\n"
            "Sincerely,",
            data.name
        );
        Notification::create("Achievement: Employment miracle", NotificationIcon::Success)->show();
    }
    else {
        stampText = "REJECTED";
        stampColor = paper::RED_INK;
        soundEffect = "explode_11.ogg";
        exitButtonText = "Cry";

        auto reason = rejectionReason(data);
        body = fmt::format(
            "Dear {},\n\n"
            "After reviewing your application very carefully for 0.3 seconds, "
            "we regret to inform you that it has been rejected.\n\n"
            "Reason: {}\n\n"
            "P.S.: {}\n\n"
            "Sincerely,",
            data.name, reason, postscript(reason)
        );

        rejections++;
        mod->setSavedValue<int>("rejections", rejections);

        char const* achievement = nullptr;
        switch (rejections) {
            case 1: achievement = "Achievement: First rejection"; break;
            case 5: achievement = "Achievement: Professionally unemployed"; break;
            case 10: achievement = "Achievement: Rejection collector"; break;
            case 25: achievement = "Achievement: Immune to rejection"; break;
            case 50: achievement = "Achievement: Why are you still here?"; break;
            default: break;
        }
        if (achievement) {
            Notification::create(achievement, NotificationIcon::Success)->show();
        }
    }

    auto shadow = CCLayerColor::create({0, 0, 0, 120}, SHEET_W, SHEET_H);
    shadow->ignoreAnchorPointForPosition(false);
    container->addChildAtPosition(shadow, Anchor::Center, {-56.f, -4.f}, {.5f, .5f});

    auto sheet = CCLayerColor::create(paper::c4b(paper::PAPER_WHITE), SHEET_W, SHEET_H);
    sheet->ignoreAnchorPointForPosition(false);
    container->addChildAtPosition(sheet, Anchor::Center, {-60.f, 0.f}, {.5f, .5f});
    auto y = [](float fromTop) { return SHEET_H - fromTop; };
    constexpr float LEFT = 16.f;

    auto drawing = CCDrawNode::create();
    sheet->addChild(drawing);

    paper::place(sheet, paper::logo(15.f), {LEFT, y(20.f)});
    paper::place(sheet, paper::text("CUBE CORP INC.", "Arial Black", 10.f), {LEFT + 20.f, y(16.f)});
    paper::place(sheet, paper::text("Human Resources (and Cubes) Department", "Arial", 5.5f, paper::GRAY), {LEFT + 20.f, y(27.f)});
    paper::drawLine(drawing, {LEFT, y(36.f)}, {SHEET_W - LEFT, y(36.f)}, .7f, paper::c4f(paper::BLACK));

    paper::place(sheet, paper::text("Cubeville, " + util::today(true), "Arial", 6.f), {SHEET_W - LEFT, y(46.f)}, {1.f, .5f});
    paper::place(sheet, paper::text(
        fmt::format("Re: Your job application (Ref. HR-001/{:04})", fileNumber),
        "Arial Black", 5.6f
    ), {LEFT, y(58.f)});

    auto bodyLabel = paper::paragraph(body, "Times New Roman", 8.5f, SHEET_W - 2 * LEFT);
    constexpr float MAX_BODY_HEIGHT = 162.f;
    float bodyHeight = bodyLabel->getContentSize().height;
    if (bodyHeight > MAX_BODY_HEIGHT) bodyLabel->setScale(MAX_BODY_HEIGHT / bodyHeight);
    paper::place(sheet, bodyLabel, {LEFT, y(68.f)}, {0.f, 1.f});

    float signatureTop = 68.f + std::min(bodyHeight, MAX_BODY_HEIGHT) + 14.f;
    auto signature = paper::text("Mr. Cube", "Segoe Script", 11.f, paper::BLUE_INK);
    signature->setRotation(-5.f);
    paper::place(sheet, signature, {LEFT + 6.f, y(signatureTop)});
    paper::place(sheet, paper::text("Director of Human Resources (and Cubes)", "Arial", 5.5f, paper::GRAY), {LEFT, y(signatureTop + 13.f)});

    paper::place(sheet, paper::text(
        fmt::format("File #{:04}   -   Total rejections: {}", fileNumber, rejections),
        "Courier New", 5.f, paper::GRAY
    ), {LEFT, y(SHEET_H - 9.f)});

    auto stamp = CCNode::create();
    auto stampLabel = paper::text(stampText, "Arial Black", 17.f, stampColor);
    stampLabel->setOpacity(225);
    auto labelSize = stampLabel->getContentSize();
    CCSize stampSize{labelSize.width + 16.f, labelSize.height + 6.f};
    stamp->setContentSize(stampSize);
    paper::place(stamp, stampLabel, {stampSize.width / 2.f, stampSize.height / 2.f}, {.5f, .5f});
    auto stampBorder = CCDrawNode::create();
    auto borderColor = paper::c4f(stampColor, .88f);
    paper::drawFrame(stampBorder, CCRect{0.f, 0.f, stampSize.width, stampSize.height}, 1.6f, borderColor);
    paper::drawFrame(stampBorder, CCRect{3.f, 3.f, stampSize.width - 6.f, stampSize.height - 6.f}, .6f, borderColor);
    stamp->addChild(stampBorder);

    stamp->setRotation(-13.f);
    stamp->setVisible(false);
    stamp->setScale(3.f);
    paper::place(sheet, stamp, {SHEET_W - 82.f, y(SHEET_H - 50.f)}, {.5f, .5f});

    stamp->runAction(CCSequence::create(
        CCDelayTime::create(.6f),
        CCShow::create(),
        CCEaseBounceOut::create(CCScaleTo::create(.4f, 1.f)),
        nullptr
    ));

    this->runAction(CCSequence::create(
        CCDelayTime::create(.65f),
        CallFuncExt::create([this, soundEffect] {
            util::playSound(soundEffect);
            m_mainLayer->runAction(CCSequence::create(
                CCMoveBy::create(.04f, {7.f, 0.f}),
                CCMoveBy::create(.04f, {-12.f, 2.f}),
                CCMoveBy::create(.04f, {9.f, -3.f}),
                CCMoveBy::create(.04f, {-4.f, 1.f}),
                nullptr
            ));
        }),
        nullptr
    ));

    auto prompt = Label::create("Now what?", "goldFont.fnt");
    prompt->setScale(.55f);
    container->addChildAtPosition(prompt, Anchor::Center, {158.f, 48.f});

    auto retryButton = Button::createWithNode(
        ButtonSprite::create("Try again", "goldFont.fnt", "GJ_button_01.png", .8f),
        [this](Button*) {
            Ref<ResponseLetterPopup> self = this;
            this->onClose(nullptr);
            if (auto popup = ApplicationPopup::create()) {
                popup->show();
            }
        }
    );
    retryButton->setScale(.75f);
    retryButton->setScaleMultiplier(1.125f);
    container->addChildAtPosition(retryButton, Anchor::Center, {158.f, 18.f});

    auto exitButton = Button::createWithNode(
        ButtonSprite::create(exitButtonText, "goldFont.fnt", "GJ_button_06.png", .8f),
        [this](Button*) { this->onClose(nullptr); }
    );
    exitButton->setScale(.75f);
    exitButton->setScaleMultiplier(1.125f);
    container->addChildAtPosition(exitButton, Anchor::Center, {158.f, -16.f});

    return true;
}

}
