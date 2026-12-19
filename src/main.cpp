#include <cstdio>
#include <string>
#include "cpptui.hpp"
#include "fh.hpp"
#include "miniaudio/miniaudio.h"
#include "themehandler.hpp"

struct currentAudio {
  std::string currentFile;
  bool isPlaying;
  int length;
};



int main() {
  printf("SoundLibre - TUI MP3 Player.");
  // This is description for cpptui app (i guess)
  cpptui::App app;
  // miniaudio Setup
  ma_result result;
  ma_engine engine;
  
  result = ma_engine_init(NULL, &engine);
  if (result != MA_SUCCESS) {
    return -1;
  }

  // Setup for the interface
  auto root = std::make_shared<cpptui::Vertical>();
  auto label = std::make_shared<cpptui::Label>("SoundLibre - totally not a spyware or bloatware.");
  auto button_themechanger = std::make_shared<cpptui::Button>("Change Theme", []() {
      changeTheme();
      switch (currentThemeIndex) {
            case 0:
                cpptui::Theme::set_theme(cpptui::Theme::Dark());
                break;
            case 1:
                cpptui::Theme::set_theme(cpptui::Theme::Light());
                break;
            case 2:
                cpptui::Theme::set_theme(cpptui::Theme::Nord());
                break;
            case 3:
                cpptui::Theme::set_theme(cpptui::Theme::TokyoNight());
                break;
            case 4:
                cpptui::Theme::set_theme(cpptui::Theme::SolarizedLight());
                break;
        }
      });
  auto button_quit = std::make_shared<cpptui::Button>("Quit", []() {
      cpptui::App::quit();
      });
  // ADding the elements to the application
  root->add(label);
  root->add(filemanager([&engine](const std::string &path) {
    ma_engine_play_sound(&engine, path.c_str(), NULL);
  }));
  root->add(button_themechanger);
  root->add(button_quit);
  // This is hotkey to exit the application.
  app.register_exit_key('q');
  // This line just runs the whole application.
  app.run(root);
  ma_engine_uninit(&engine);
}
