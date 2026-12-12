// Included inside udm, after Form.
inline HGLOBAL savedFileDropData(const std::vector<fs::path>& paths){
 std::wstring names;
 for(const auto& path:paths){
  if(!fs::is_regular_file(path))continue;
  names+=fs::absolute(path).wstring();
  names.push_back(L'\0');
 }
 if(names.empty())return nullptr;
 names.push_back(L'\0');
 const auto nameBytes=names.size()*sizeof(wchar_t);
 auto memory=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,sizeof(DROPFILES)+nameBytes);
 if(!memory)throw std::runtime_error("Cannot prepare the file drag.");
 auto data=static_cast<DROPFILES*>(GlobalLock(memory));
 if(!data){
  GlobalFree(memory);
  throw std::runtime_error("Cannot prepare the file drag.");
 }
 data->pFiles=sizeof(DROPFILES);
 data->fWide=TRUE;
 memcpy(data+1,names.data(),nameBytes);
 GlobalUnlock(memory);
 return memory;
}
inline DROPEFFECT dragSavedFiles(const std::vector<fs::path>& paths){
 COleDataSource source;
 const auto memory=savedFileDropData(paths);
 if(!memory)return DROPEFFECT_NONE;
 source.CacheGlobalData(CF_HDROP,memory);
 return source.DoDragDrop(DROPEFFECT_COPY|DROPEFFECT_LINK);
}
class FileDragIcon:public CStatic {
 DECLARE_MESSAGE_MAP()
 HICON typeIcon=nullptr;bool typeIconLoaded=false;
 AsyncFileIcons::Watch iconWatch;std::function<void()> iconReady;
 std::string extension;
 static AsyncFileIcons& iconLoader(){static AsyncFileIcons loader(FileIconMode::LargeWithType);return loader;}
 void drawIcon(CDC& dc){CRect r;GetClientRect(&r);dc.FillSolidRect(r,uiDark?uiBackground():GetSysColor(COLOR_BTNFACE));DrawIconEx(dc.m_hDC,0,0,typeIcon?typeIcon:AfxGetApp()->LoadIcon(1),r.Width(),r.Height(),0,nullptr,DI_NORMAL);}
 afx_msg void OnPaint(){CPaintDC dc(this);drawIcon(dc);}
 afx_msg LRESULT OnPrintClient(WPARAM dc,LPARAM){drawIcon(*CDC::FromHandle((HDC)dc));return 0;}
 afx_msg void OnLButtonDown(UINT flags,CPoint point){
  CStatic::OnLButtonDown(flags,point);
  ClientToScreen(&point);
  if(!::DragDetect(m_hWnd,point))return;
  try{dragSavedFiles({dragPath()});}catch(const std::exception& e){error(this,e);}
 }
 afx_msg BOOL OnSetCursor(CWnd*,UINT,UINT){::SetCursor(::LoadCursor(nullptr,IDC_HAND));return TRUE;}
public:
 fs::path path;
 std::function<fs::path()> resolvePath;
 fs::path dragPath()const{return resolvePath?resolvePath():path;}
 ~FileDragIcon(){if(typeIcon)DestroyIcon(typeIcon);}
 BOOL Create(DWORD style,const RECT& rect,CWnd* owner,UINT id){return CStatic::Create(L"Drag downloaded file",style|SS_ICON|SS_NOTIFY,rect,owner,id);}
 void refreshIcon(){
  // All completion dialogs share one Shell worker. Cold first paint uses the app icon.
  static std::deque<FileIconResult> recent;
  for(auto& result:iconLoader().take()){
   recent.push_back(std::move(result));
   if(recent.size()>64)recent.pop_front();
  }
  if(typeIconLoaded||path.empty())return;
  const auto entry=std::find_if(recent.rbegin(),recent.rend(),[this](const auto& result){return result.extension==extension;});
  if(entry==recent.rend()){
   if(!iconWatch.pending()&&iconReady)iconWatch=iconLoader().watch(extension,iconReady);
   iconLoader().request(extension);
   return;
  }
  iconWatch.reset();typeIconLoaded=true;
  if(entry->icon){typeIcon=CopyIcon(entry->icon);Invalidate();}
 }
 void setReadyNotification(std::function<void()> wake){iconReady=std::move(wake);}
 void setPath(const fs::path& value){
  const auto next=lower(utf8(value.extension().wstring()));
  const bool typeChanged=path.empty()||extension!=next;
  path=value;
  if(!typeChanged)return;
  if(typeIcon)DestroyIcon(typeIcon);
  typeIcon=nullptr;typeIconLoaded=false;iconWatch.reset();
  extension=next;
  refreshIcon();
  Invalidate();
 }
};
BEGIN_MESSAGE_MAP(FileDragIcon,CStatic)
 ON_WM_PAINT()
 ON_MESSAGE(WM_PRINTCLIENT,OnPrintClient)
 ON_WM_LBUTTONDOWN()
 ON_WM_SETCURSOR()
END_MESSAGE_MAP()
class FileDragList:public CListCtrl {
 DECLARE_MESSAGE_MAP()
 CImageList icons;
 afx_msg void OnBeginDrag(NMHDR*,LRESULT* result){*result=0;try{dragSavedFiles({dragPath()});}catch(const std::exception& e){error(this,e);}}
public:
 fs::path path;
 std::function<fs::path()> resolvePath;
 fs::path dragPath()const{return resolvePath?resolvePath():path;}
 BOOL Create(DWORD style,const RECT& rect,CWnd* owner,UINT id){
  if(!CListCtrl::Create(style|WS_BORDER|LVS_SMALLICON|LVS_NOSCROLL|LVS_NOCOLUMNHEADER,rect,owner,id))return FALSE;
  icons.Create(16,16,ILC_COLOR32|ILC_MASK,1,1);icons.Add(AfxGetApp()->LoadIcon(1));SetImageList(&icons,LVSIL_SMALL);SetBkColor(uiDark?uiBackground():GetSysColor(COLOR_BTNFACE));SetTextBkColor(CLR_NONE);SetTextColor(uiForeground());InsertItem(0,L"",0);return TRUE;
 }
 void setPath(const fs::path& value){path=value;SetWindowText(cs(utf8(path.filename().wstring())));SetItemText(0,0,L"");}
};
BEGIN_MESSAGE_MAP(FileDragList,CListCtrl)
 ON_NOTIFY_REFLECT(LVN_BEGINDRAG,OnBeginDrag)
END_MESSAGE_MAP()
