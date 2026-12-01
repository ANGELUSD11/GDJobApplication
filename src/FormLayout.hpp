#pragma once

#include "PaperSection.hpp"

namespace job_application {

namespace form_layout {
    inline constexpr float PAPER_WIDTH = 380.f;
    inline constexpr float VIEW_HEIGHT = 300.f;
    inline constexpr float LEFT = PaperSection::MARGIN;
    inline constexpr float RIGHT = PAPER_WIDTH - PaperSection::MARGIN;

    inline constexpr float SIGNATURE_LINE_START = 240.f;
    inline constexpr float SIGNATURE_TOP = 95.f;
    inline constexpr float SUBMIT_BUTTON_TOP = 20.f;
}

}
