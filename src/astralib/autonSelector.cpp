#include "astralib/api.hpp"

using namespace astralib;

AutonSelector::AutonSelector() {
    auton_count = 0;
    auton_page_current = 0;
    Autons = {};
}

AutonSelector::AutonSelector(std::vector<Auton> autons) {
    auton_count = autons.size();
    auton_page_current = 0;
    Autons = {};
    Autons.assign(autons.begin(), autons.end());
}

void AutonSelector::selected_auton_print() {
    if (auton_count == 0) return; // cus i am shit and cannot code a single auton
    for (int i = 0; i < 8; i++) {
        pros::lcd::clear_line(i);
    }
    astralib::screen_print("Page " + std::to_string(auton_page_current + 1) + "\n" + Autons[auton_page_current].Name);
}

void AutonSelector::selected_auton_call() {
    if (auton_count == 0) return; // because i am still a fucking retard that cannot fucking code for shit
    Autons[last_auton_page_current].auton_call();
}

void AutonSelector::autons_add(std::vector<Auton> autons) {
    auton_count += autons.size();
    auton_page_current = 0;
    Autons.assign(autons.begin(), autons.end());
}
