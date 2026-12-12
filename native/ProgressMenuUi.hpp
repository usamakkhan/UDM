// Included inside udm. Capture under the existing model snapshot lock; render
// and open the menu from values only. Refresh plans decode only when inputs change.
enum class ProgressMenuAction {CopyAddress,OpenFolder,OpenWith,PauseRecording,ResumeRecording};
// Presentation actions can remain available while another window saves. Own
// accepted/queued work must not be destroyed or reentered through a popup.
inline bool progressMenuChoiceAllowed(UINT choice,bool modelBusy,bool ownPending){
 if(ownPending)return false;
 if(choice==6||choice==8)return true;
 return choice>=1&&choice<=10&&!modelBusy;
}
inline void populateProgressMenu(CMenu& menu,const ProgressMenuState& state,bool modelBusy=false,bool ownPending=false){
 const auto flags=[&](UINT choice,bool eligible=true){return MF_STRING|((eligible&&progressMenuChoiceAllowed(choice,modelBusy,ownPending))?MF_ENABLED:MF_GRAYED);};
 menu.AppendMenu(flags(1,state.refresh),1,uiText("progress.menu.refresh",L"Refresh download address..."));
 menu.AppendMenu(flags(2),2,uiText("progress.menu.properties",L"Download properties..."));menu.AppendMenu(flags(3),3,uiText("progress.menu.copy",L"Copy download address"));menu.AppendMenu(MF_SEPARATOR);
 menu.AppendMenu(flags(4),4,uiText("progress.menu.folder",L"Open folder"));menu.AppendMenu(flags(5,state.canOpen),5,uiText("progress.menu.open-with",L"Open with..."));menu.AppendMenu(MF_SEPARATOR);
 menu.AppendMenu(flags(6),6,uiText("progress.menu.hide",L"Hide progress window"));menu.AppendMenu(flags(7),7,uiText("progress.menu.customize",L"Customize download progress dialog..."));menu.AppendMenu(flags(8),8,uiText("progress.menu.information",L"Download information..."));
 menu.AppendMenu(flags(9,!state.complete),9,uiText("progress.menu.completion",L"Additional completion options..."));
 if(state.recording){menu.AppendMenu(MF_SEPARATOR);menu.AppendMenu(flags(10,state.recordingCanResume),10,state.saving?uiText("progress.menu.retry-save",L"Retry save"):state.recordingActive?uiText("progress.menu.pause-recording",L"Pause recording"):uiText("progress.menu.resume-recording",L"Resume recording"));}
}
