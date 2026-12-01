#include "FormLayout.hpp"
#include "JobApplication.hpp"
#include "Paper.hpp"
#include "PaperSection.hpp"

#include <algorithm>

using namespace geode::prelude;

namespace job_application {

using namespace form_layout;

namespace {
    constexpr float L = LEFT;
    constexpr float R = RIGHT;

    struct NoteRule {
        int minimum;
        char const* text;
    };

    void attachRedNote(TextInput* input, CCLabelTTF* note, std::vector<NoteRule> rules) {
        input->setCallback([note, rules = std::move(rules)](std::string const& value) {
            int number = utils::numFromString<int>(value).unwrapOr(-1);
            auto rule = std::ranges::find_if(rules, [number](NoteRule const& r) { return number >= r.minimum; });
            note->setString(rule != rules.end() ? rule->text : " ");
        });
    }

    SimplePlayer* createPlayerPhoto() {
        auto gm = GameManager::get();
        auto photo = SimplePlayer::create(gm->getPlayerFrame());
        photo->updatePlayerFrame(gm->getPlayerFrame(), IconType::Cube);
        photo->setColors(gm->colorForIdx(gm->getPlayerColor()), gm->colorForIdx(gm->getPlayerColor2()));
        if (gm->getPlayerGlow()) {
            photo->setGlowOutline(gm->colorForIdx(gm->getPlayerGlowColor()));
        }
        else {
            photo->disableGlowOutline();
        }
        photo->setScale(1.25f);
        return photo;
    }
}

PaperSection* ApplicationPopup::createHeader() {
    auto section = PaperSection::create(PAPER_WIDTH, 96.f, "header-section"_spr);

    section->place(paper::logo(16.f), L, 21.f);
    section->printed("CUBE CORP INC.", L + 21.f, 16.f, 10.5f, "Arial Black");
    section->printed("Human Resources (and Cubes) Department", L + 21.f, 28.f, 5.8f)->setColor(paper::GRAY);
    section->printed("JOB APPLICATION", L, 51.f, 17.f, "Arial Black");
    section->printed("Form HR-001  -  Rev. 2.2  -  Mandatory", L, 66.f, 6.f, "Courier New")->setColor(paper::GRAY);
    section->place(paper::paragraph(
        "Please write clearly. Illegible applications will be rejected. Legible ones, too.",
        "Arial", 6.f, 270.f, paper::GRAY
    ), L, 80.f);

    CCRect photoBox{306.f, section->y(80.f), 56.f, 66.f};
    paper::fillRect(section->drawing(), photoBox, paper::c4f({214, 228, 242}));
    paper::drawFrame(section->drawing(), photoBox, .6f, paper::c4f(paper::BLACK));
    auto photo = createPlayerPhoto();
    photo->setPosition({photoBox.getMidX(), photoBox.getMidY() + 4.f});
    section->addChild(photo);
    section->place(paper::text("PHOTO", "Arial Black", 4.8f, paper::GRAY), photoBox.getMidX(), 74.f, {.5f, .5f});

    paper::drawLine(section->drawing(), {L, section->y(92.f)}, {R, section->y(92.f)}, .8f, paper::c4f(paper::BLACK));
    return section;
}

PaperSection* ApplicationPopup::createPersonalInfo() {
    auto section = PaperSection::create(PAPER_WIDTH, 90.f, "personal-info-section"_spr);
    section->band("1.  PERSONAL INFORMATION", 8.f);
    section->binderHole(74.f);

    section->printed("Full name:", L, 26.f);
    m_nameInput = section->field(62.f, R, 26.f, CommonFilter::Text, 32);

    section->printed("Age:", L, 44.f);
    m_ageInput = section->field(36.f, 64.f, 44.f, CommonFilter::Uint, 3);
    m_ageInput->setNumericMode(true);
    section->printed("in cube years", 68.f, 44.f, 6.f)->setColor(paper::GRAY);

    section->printed("GD username:", 150.f, 44.f);
    m_usernameInput = section->field(206.f, R, 44.f, CommonFilter::Text, 20);
    auto usernameNote = section->redNote(300.f, 34.f, -6.f);
    m_usernameInput->setCallback([usernameNote](std::string const& value) {
        bool hasXX = utils::string::contains(utils::string::toLower(value), "xx");
        usernameNote->setString(hasXX ? "xX? -10 points" : " ");
    });

    section->printed("Position applied for (check all that apply):", L, 62.f);
    m_spikeJumperToggle = section->option("Spike Jumper", L + 4.f, 77.f);
    m_demonVerifierToggle = section->option("Demon Verifier", 135.f, 77.f);
    m_internToggle = section->option("Intern (unpaid)", 258.f, 77.f);
    return section;
}

PaperSection* ApplicationPopup::createEducation() {
    auto section = PaperSection::create(PAPER_WIDTH, 128.f, "education-section"_spr);
    section->band("2.  EDUCATION AND EXPERIENCE", 8.f);

    section->printed("Education:", L, 26.f);
    section->option("High school", 66.f, 26.f);
    section->option("College", 136.f, 26.f);
    m_stereoMadnessToggle = section->option("Beat Stereo Madness", 210.f, 26.f);
    m_extremeDemonToggle = section->option("Beat an Extreme Demon (no noclip)", 66.f, 42.f, [](Toggler*, bool checked) {
        if (checked) {
            Notification::create("Lie detector: 98% noclip", NotificationIcon::Warning)->show();
        }
    });
    section->option("PhD in wave", 258.f, 42.f);

    section->printed("Years of experience in Geometry Dash 2.3:", L, 61.f);
    m_experienceInput = section->field(168.f, 196.f, 61.f, CommonFilter::Uint, 2);
    m_experienceInput->setNumericMode(true);
    attachRedNote(m_experienceInput, section->redNote(204.f, 59.f), {
        {20, "Liar"},
        {10, "In 2.3? Sure..."},
        {0, "10 years minimum!"},
    });

    section->printed("Previous work experience:", L, 79.f);
    constexpr float tableTop = 87.f, headerBottom = 98.f, tableBottom = 116.f;
    float const columns[] = {L, 140.f, 250.f, R};
    auto black = paper::c4f(paper::BLACK);
    auto draw = section->drawing();
    paper::fillRect(draw, CCRect{L, section->y(headerBottom), R - L, headerBottom - tableTop}, paper::c4f({226, 226, 230}));
    paper::drawFrame(draw, CCRect{L, section->y(tableBottom), R - L, tableBottom - tableTop}, .6f, black);
    paper::drawLine(draw, {L, section->y(headerBottom)}, {R, section->y(headerBottom)}, .45f, black);

    char const* const headers[] = {"COMPANY", "POSITION", "REASON FOR LEAVING"};
    TextInput** cells[] = {&m_companyInput, &m_positionInput, &m_reasonInput};
    size_t const maxChars[] = {24, 20, 28};
    for (int i = 0; i < 3; ++i) {
        if (i > 0) {
            paper::drawLine(draw, {columns[i], section->y(tableTop)}, {columns[i], section->y(tableBottom)}, .45f, black);
        }
        section->place(
            paper::text(headers[i], "Arial Black", 5.2f),
            (columns[i] + columns[i + 1]) / 2.f, (tableTop + headerBottom) / 2.f, {.5f, .5f}
        );
        *cells[i] = section->field(
            columns[i] + 2.f, columns[i + 1] - 2.f, (headerBottom + tableBottom) / 2.f,
            CommonFilter::Text, maxChars[i], "", false
        );
    }
    return section;
}

PaperSection* ApplicationPopup::createSalary() {
    auto section = PaperSection::create(PAPER_WIDTH, 74.f, "salary-section"_spr);
    section->band("3.  SALARY AND AVAILABILITY", 8.f);

    section->printed("Expected salary:", L, 26.f);
    m_salaryInput = section->field(80.f, 142.f, 26.f, CommonFilter::Uint, 9);
    m_salaryInput->setNumericMode(true);
    section->printed("orbs / month", 146.f, 26.f, 6.5f);
    attachRedNote(m_salaryInput, section->redNote(200.f, 24.f), {
        {500000, "LMAO no"},
        {50000, "Excuse me??"},
        {5000, "Hmm... we'll see"},
        {1, "Humble. We like that :)"},
        {0, "Free? Suspicious..."},
    });

    section->printed("Availability:", L, 44.f);
    m_availabilityToggles = {
        section->option("Mornings", 80.f, 44.f),
        section->option("Afternoons", 134.f, 44.f),
        section->option("Nights", 196.f, 44.f),
        section->option("25 hours a day", 240.f, 44.f),
    };

    section->printed("Languages:", L, 60.f);
    section->option("English", 80.f, 60.f);
    section->option("Spanish", 134.f, 60.f);
    m_spikeLanguageToggle = section->option("Spike language", 196.f, 60.f);
    return section;
}

PaperSection* ApplicationPopup::createQuestions() {
    auto section = PaperSection::create(PAPER_WIDTH, 120.f, "questions-section"_spr);
    section->band("4.  INTERVIEW QUESTIONS", 8.f);

    auto coffee = ccColor3B{150, 105, 55};
    paper::drawRing(section->drawing(), {326.f, section->y(62.f)}, 22.f, 2.2f, paper::c4f(coffee, .22f));
    paper::drawRing(section->drawing(), {323.f, section->y(64.f)}, 19.5f, .8f, paper::c4f(coffee, .14f));

    section->printed("a)  Why do you want to work at CUBE CORP?", L, 26.f);
    m_whyInput = section->textArea(32.f, 2, 140, "Hint: \"for the money\" is not the right answer");

    section->printed("b)  Where do you see yourself in 5 years?", L, 74.f);
    m_fiveYearsInput = section->textArea(80.f, 2, 140, "Be honest. Nobody is going to read this anyway.");
    return section;
}

PaperSection* ApplicationPopup::createStatement() {
    auto section = PaperSection::create(PAPER_WIDTH, 122.f, "statement-section"_spr);
    m_statementSection = section;
    section->band("5.  SWORN STATEMENT", 8.f);

    char const* const statements[] = {
        "I swear I do NOT use noclip, speedhack or macros.",
        "I agree to be paid in orbs.",
        "I agree to work 25 hours a day, 8 days a week.",
        "I accept that my boss is, literally, a cube.",
    };
    float top = 25.f;
    for (auto statement : statements) {
        m_statementToggles.push_back(section->option(statement, L + 4.f, top));
        top += 15.f;
    }

    auto black = paper::c4f(paper::BLACK);
    section->printed("Date:", L, 98.f);
    paper::drawLine(section->drawing(), {40.f, section->y(103.f)}, {114.f, section->y(103.f)}, .55f, black);
    section->place(paper::text(util::today(false), "Segoe Print", 7.5f, paper::BLUE_INK), 46.f, 97.f)->setRotation(-2.f);

    section->printed("Applicant's signature:", 148.f, 98.f);
    paper::drawLine(section->drawing(), {SIGNATURE_LINE_START, section->y(103.f)}, {R, section->y(103.f)}, .55f, black);
    m_signatureHint = section->place(
        paper::text("(tap here to sign)", "Arial", 5.f, paper::LIGHT_GRAY), (SIGNATURE_LINE_START + R) / 2.f, 109.f, {.5f, .5f}
    );
    m_signatureNote = section->redNote(250.f, 117.f, -3.f);

    auto signArea = CCNode::create();
    signArea->setContentSize({R - SIGNATURE_LINE_START, 24.f});
    auto signButton = Button::createWithNode(signArea, [this](Button*) { this->sign(); });
    signButton->setID("signature-area"_spr);
    signButton->setAnimationType(Button::AnimationType::None);
    signButton->setSwallowTouches(false);
    signButton->setDragCancelDistance(8.f);
    section->place(signButton, (SIGNATURE_LINE_START + R) / 2.f, SIGNATURE_TOP - 2.f, {.5f, .5f});
    return section;
}

PaperSection* ApplicationPopup::createHRSection() {
    auto section = PaperSection::create(PAPER_WIDTH, 92.f, "hr-section"_spr);
    section->binderHole(30.f);

    CCRect hrBox{L, section->y(82.f), R - L, 74.f};
    paper::fillRect(section->drawing(), hrBox, paper::c4f({236, 236, 238}));
    paper::drawFrame(section->drawing(), hrBox, .7f, paper::c4f(paper::BLACK));
    section->printed("FOR HUMAN RESOURCES USE ONLY  -  DO NOT WRITE IN THIS AREA", L + 6.f, 17.f, 5.6f, "Arial Black");

    section->printed("Result:", L + 6.f, 34.f);
    section->place(paper::checkbox(false), 58.f, 34.f);
    section->printed("ELIGIBLE", 70.f, 34.f, 6.5f, "Arial Black");
    section->place(paper::checkbox(true, paper::RED_INK), 116.f, 34.f);
    section->printed("NOT ELIGIBLE", 128.f, 34.f, 6.5f, "Arial Black");

    section->printed("Interviewer:", 200.f, 34.f);
    section->place(paper::text("Mr. Cube", "Segoe Script", 8.f, paper::RED_INK), 248.f, 33.f)->setRotation(-3.f);

    section->printed("Comments:", L + 6.f, 52.f);
    section->place(
        paper::text("Already decided. No need to even read it.", "Segoe Print", 7.f, paper::RED_INK), 64.f, 53.f
    )->setRotation(-2.f);

    section->printed("Approved salary:", L + 6.f, 70.f);
    section->place(paper::text("0 orbs (and thank you)", "Segoe Print", 7.f, paper::RED_INK), 86.f, 70.f);
    return section;
}

PaperSection* ApplicationPopup::createFooter() {
    auto section = PaperSection::create(PAPER_WIDTH, 108.f, "footer-section"_spr);
    m_footerSection = section;

    m_submitButton = Button::createWithNode(
        ButtonSprite::create("SUBMIT APPLICATION", "goldFont.fnt", "GJ_button_01.png", .8f),
        [this](Button*) { this->onSubmit(); }
    );
    m_submitButton->setID("submit-button"_spr);
    m_submitButton->setScale(.75f);
    m_submitButton->setScaleMultiplier(1.1f);
    section->place(m_submitButton, PAPER_WIDTH / 2.f, SUBMIT_BUTTON_TOP, {.5f, .5f});

    m_submitNote = section->redNote(PAPER_WIDTH / 2.f, 50.f, -2.f);
    m_submitNote->setAnchorPoint({.5f, .5f});

    paper::drawLine(section->drawing(), {L, section->y(74.f)}, {R, section->y(74.f)}, .5f, paper::c4f(paper::LIGHT_GRAY));
    section->place(paper::text(
        "CUBE CORP INC.  -  Form HR-001  -  Rev. 2.2  -  Page 1 of 1", "Courier New", 5.5f, paper::GRAY
    ), PAPER_WIDTH / 2.f, 84.f, {.5f, .5f});
    section->place(paper::text(
        "This application does not guarantee employment. In fact, it guarantees the opposite.", "Arial", 5.f, paper::GRAY
    ), PAPER_WIDTH / 2.f, 95.f, {.5f, .5f});
    return section;
}

}
