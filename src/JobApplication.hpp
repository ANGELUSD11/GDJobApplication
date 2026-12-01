#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/ui/LoadingSpinner.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/Scrollbar.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/ui/Toggler.hpp>

#include <string>
#include <vector>

namespace job_application {

struct ApplicationData {
    std::string name;
    int age = -1;
    std::string gdUsername;

    bool wantsSpikeJumper = false;
    bool wantsDemonVerifier = false;
    bool wantsIntern = false;

    bool beatStereoMadness = false;
    bool beatExtremeDemon = false;
    int yearsOfExperience = -1;
    std::string previousCompany;
    std::string previousPosition;
    std::string reasonForLeaving;

    int salary = -1;
    bool hasAvailability = false;
    bool speaksSpikeLanguage = false;

    std::string whyWorkHere;
    std::string fiveYears;
};

class PaperSection;

class ApplicationPopup : public geode::Popup {
protected:
    geode::ScrollLayer* m_scroll = nullptr;
    PaperSection* m_statementSection = nullptr;
    PaperSection* m_footerSection = nullptr;

    geode::TextInput* m_nameInput = nullptr;
    geode::TextInput* m_ageInput = nullptr;
    geode::TextInput* m_usernameInput = nullptr;
    geode::Toggler* m_spikeJumperToggle = nullptr;
    geode::Toggler* m_demonVerifierToggle = nullptr;
    geode::Toggler* m_internToggle = nullptr;

    geode::Toggler* m_stereoMadnessToggle = nullptr;
    geode::Toggler* m_extremeDemonToggle = nullptr;
    geode::TextInput* m_experienceInput = nullptr;
    geode::TextInput* m_companyInput = nullptr;
    geode::TextInput* m_positionInput = nullptr;
    geode::TextInput* m_reasonInput = nullptr;

    geode::TextInput* m_salaryInput = nullptr;
    std::vector<geode::Toggler*> m_availabilityToggles;
    geode::Toggler* m_spikeLanguageToggle = nullptr;

    geode::TextInput* m_whyInput = nullptr;
    geode::TextInput* m_fiveYearsInput = nullptr;

    std::vector<geode::Toggler*> m_statementToggles;
    cocos2d::CCLabelTTF* m_signature = nullptr;
    cocos2d::CCLabelTTF* m_signatureHint = nullptr;

    cocos2d::CCLabelTTF* m_signatureNote = nullptr;
    cocos2d::CCLabelTTF* m_submitNote = nullptr;

    geode::Button* m_submitButton = nullptr;
    int m_escapes = 0;

    bool init();

    PaperSection* createHeader();
    PaperSection* createPersonalInfo();
    PaperSection* createEducation();
    PaperSection* createSalary();
    PaperSection* createQuestions();
    PaperSection* createStatement();
    PaperSection* createHRSection();
    PaperSection* createFooter();

    void sign();
    void onSubmit();
    bool validate();
    bool dodgeClick();
    ApplicationData collectData();

public:
    static ApplicationPopup* create();
};

class ProcessingPopup : public geode::Popup {
protected:
    ApplicationData m_data;
    geode::Label* m_message = nullptr;

    bool init(ApplicationData data);
    void finish();
    void keyBackClicked() override {}

public:
    static ProcessingPopup* create(ApplicationData data);
};

class ResponseLetterPopup : public geode::Popup {
protected:
    bool init(ApplicationData const& data);

public:
    static ResponseLetterPopup* create(ApplicationData const& data);
};

}
