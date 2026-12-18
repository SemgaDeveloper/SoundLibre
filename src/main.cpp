#include <cstdio>
#include <string>
#include "cpptui.hpp"
#include "fh.hpp"
#include "miniaudio/miniaudio.h"
#include "themehandler.hpp"

int main() {
  printf("SoundLibre - TUI MP3 Player.");
  // This is description for cpptui app (i guess)
  cpptui::App app;
  // This is the whole interface variable (root)
  auto root = std::make_shared<cpptui::Vertical>();
  // This is label.
  auto label = std::make_shared<cpptui::Label>("SoundLibre - totally not a spyware or bloatware.");
  // These button changes interface color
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
  // This is unused for now, i will modify it to be an actual file manager in the next versions.
  // auto fm = std::make_shared<cpptui::VerticalSpacer>(1);
  // This is button used for quitting the application.
  auto input_file = std::make_shared<cpptui::Input>();
  input_file->placeholder = "Enter path to file to play.";
  auto button_quit = std::make_shared<cpptui::Button>("Quit", []() {
      cpptui::App::quit();
      });
  // These lines of code is being used to add the interface elements that i written before.
  root->add(label);
  root->add(input_file);
  root->add(button_themechanger);
  root->add(button_quit);
  // This is hotkey to exit the application.
  app.register_exit_key('q');
  // This line just runs the whole application.
  app.run(root);
}
