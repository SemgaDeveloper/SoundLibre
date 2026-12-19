#pragma once

#include <cstdio>
#include <string>
#include <vector>

std::vector<std::string> themes = {
    "Dark",
    "Light",
    "Nord",
    "TokyoNight",
    "SolarizedLight"
};

std::size_t currentThemeIndex = 0;

void changeTheme() {
    if (themes.empty()) return;
    currentThemeIndex = (currentThemeIndex + 1) % themes.size();
}

const std::string& getCurrentTheme() {
    return themes[currentThemeIndex];
}

