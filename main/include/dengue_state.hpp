#ifndef DENGUE_STATE_HPP
#define DENGUE_STATE_HPP

#include <iostream>
#include <nlohmann/json.hpp>

// Human SEIR + Mosquito SEI compartments 
struct DengueState {
    double S, E, I, R;
    double S_m, E_m, I_m;
    double day;
    DengueState()
      : S(0.0), E(0.0), I(0.0), R(0.0),
        S_m(0.0), E_m(0.0), I_m(0.0),
        day(0.0) {}
};

inline bool operator!=(const DengueState& a, const DengueState& b) {
    return a.S != b.S || a.E != b.E || a.I != b.I || a.R != b.R
        || a.S_m != b.S_m || a.E_m != b.E_m || a.I_m != b.I_m
        || a.day != b.day;
}

inline std::ostream& operator<<(std::ostream& os, const DengueState& s) {
    os << "<" << s.S << "," << s.E << "," << s.I << "," << s.R
       << "," << s.S_m << "," << s.E_m << "," << s.I_m
       << "," << s.day << ">";
    return os;
}

inline void from_json(const nlohmann::json& j, DengueState& s) {
    j.at("S").get_to(s.S);
    j.at("E").get_to(s.E);
    j.at("I").get_to(s.I);
    j.at("R").get_to(s.R);
    if (j.contains("S_m")) j.at("S_m").get_to(s.S_m);
    if (j.contains("E_m")) j.at("E_m").get_to(s.E_m);
    if (j.contains("I_m")) j.at("I_m").get_to(s.I_m);
    if (j.contains("day")) j.at("day").get_to(s.day);
}

#endif // DENGUE_STATE_HPP
