#pragma once

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include "cpptui.hpp"

/// @brief Returns true if the file has an extension miniaudio can decode.
inline bool is_audio(const std::string &path) {
  std::string ext = std::filesystem::path(path).extension().string();
  std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
    return static_cast<char>(std::tolower(c));
  });
  return ext == ".mp3" || ext == ".wav" || ext == ".flac";
}

/// @brief Builds the file manager widget. Caller owns it and adds it to root.
inline std::shared_ptr<cpptui::Widget>
filemanager(std::function<void(const std::string &)> play) {
  auto explorer = std::make_shared<cpptui::FileExplorer>(".");
  explorer->min_height = 8;
  explorer->on_file_selected = [play](std::string path) {
    if (is_audio(path)) play(path);
  };
  return explorer;
}
