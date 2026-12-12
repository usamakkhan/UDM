#pragma once
#include "ProgressStatusText.hpp"
#include <array>
namespace udm {
inline std::string progressPrimaryCaption(std::string_view command,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return std::string(command);
 struct Entry {const char* command;const char* key;};static constexpr Entry values[]={
  {"Start","start"},{"Open","open"},{"Stop wait","stop-wait"},{"Pause","pause"},{"Saving...","saving"},{"Recording...","recording"},
  {"Stop and save","stop-save"},{"Save recording","save-recording"},{"Refresh...","refresh"},{"Retry save","retry-save"},{"Resume","resume"},
  {"Restart","restart"},{"Retry","retry"},{"Pausing...","pausing"},{"Cancel","cancel"},{"Close","close"}};
 for(const auto& value:values)if(command==value.command)return utf8(uiText(std::string("progress.action.")+value.key,wide(std::string(command)).c_str(),locale));return std::string(command);
}
inline const std::array<const char*,4>& progressPowerCommands(){static constexpr std::array<const char*,4> commands={"Shut down","Restart","Sleep","Hibernate"};return commands;}
inline const char* progressPowerCommand(int index){if(index<0||index>=(int)progressPowerCommands().size())throw std::invalid_argument("Choose a valid completion action.");return progressPowerCommands()[index];}
inline std::string progressPowerCaption(int index,UiLocale locale=activeUiLocale()){const auto command=progressPowerCommand(index);if(locale==UiLocale::English)return command;return utf8(uiText("progress.power."+std::to_string(index),wide(command).c_str(),locale));}
}
