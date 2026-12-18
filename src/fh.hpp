#pragma once

#include <cstdio>
#include <fstream>
#include "cpptui.hpp"

void filemanager() {
  auto layout = std::make_shared<cpptui::Vertical>();
  layout->add(std::make_shared<cpptui::Label>("Choose the file, that you want to play."));
}

