#include <windows.h>
#include <winstring.h>
#include <tlhelp32.h>
#include <roapi.h>
#include <shlwapi.h>
#include <shlobj.h>
typedef struct Obj { HRESULT (WINAPI **v)(void*,...); } *O;
#define call(o,i,...) ((o)->v[i](o,__VA_ARGS__))
void drop(O o){if(o)o->v[2](o);}
GUID factory={0x2050c4ee,0x11a0,0x57de,{0xae,0xd7,0xc9,0x7c,0x70,0x33,0x82,0x45}};
GUID info={0x00000036,0,0,{0xc0,0,0,0,0,0,0,0x46}};
int finish(O op,void* result){
 O a=NULL;int st=0;
 if(!op||FAILED(call(op,0,&info,&a)))return 0;
 for(int i=0;i<250;i++){if(FAILED(call(a,7,&st))||st)break;Sleep(10);}
 drop(a);return st==1&&SUCCEEDED(call(op,8,result));
}
DWORD WINAPI action(void *next){
 if(FAILED(RoInitialize(RO_INIT_MULTITHREADED)))return 1;
 O f=NULL,op=NULL,m=NULL,list=NULL;
 HSTRING name=NULL;
 WCHAR cls[]=L"Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager";
 WindowsCreateString(cls,lstrlenW(cls),&name);
 unsigned n=0;BYTE done=0;
 if(SUCCEEDED(RoGetActivationFactory(name,&factory,(void**)&f))&&SUCCEEDED(call(f,6,&op))&&finish(op,&m)&&m&&SUCCEEDED(call(m,7,&list))&&list)call(list,7,&n);
 for(unsigned i=0;i<n&&!done;i++){
  O s=NULL,r=NULL;HSTRING id=NULL;
  if(SUCCEEDED(call(list,6,i,&s))&&s&&SUCCEEDED(call(s,6,&id))&&StrStrIW(WindowsGetStringRawBuffer(id,NULL),L"Spotify"))
   if(SUCCEEDED(call(s,next?16:20,&r)))finish(r,&done);
  WindowsDeleteString(id);drop(r);drop(s);
 }
 drop(list);drop(m);drop(op);drop(f);WindowsDeleteString(name);RoUninitialize();return done;
}
int spotify(){
 HANDLE h=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
 if(h==INVALID_HANDLE_VALUE)return -1;
 PROCESSENTRY32W e={sizeof(e)};int yes=0;
 for(BOOL ok=Process32FirstW(h,&e);ok;ok=Process32NextW(h,&e))
 if(!lstrcmpiW(e.szExeFile,L"Spotify.exe")){yes=1;break;}
 CloseHandle(h);return yes;
}
int bound=0,test=0;UINT_PTR pending=0;DWORD last;
void update(int on){
 if(on==1&&!bound)bound=RegisterHotKey(NULL,1,MOD_NOREPEAT,VK_ADD);
 if(!on&&bound){UnregisterHotKey(NULL,1);bound=0;if(pending)KillTimer(NULL,pending);pending=0;}
}
void sendcmd(int next){
 if(test){test=test*10+1+next;return;}
 HANDLE t=CreateThread(NULL,0,action,(void*)(INT_PTR)next,0,NULL);if(t)CloseHandle(t);
}
void press(DWORD now){
 if(pending){KillTimer(NULL,pending);pending=0;if(now-last<=300){sendcmd(1);return;}sendcmd(0);}
 last=now;pending=SetTimer(NULL,0,300,NULL);
}
int WINAPI wWinMain(HINSTANCE a,HINSTANCE b,LPWSTR args,int show){
 if(!wcscmp(args,L"/test")){
  test=1;update(1);if(!bound)bound=1;
  press(100);press(300);press(800);MSG msg;
  if(GetMessageW(&msg,NULL,WM_TIMER,WM_TIMER)>0)sendcmd(0);
  update(0);return test==121&&!bound?0:11;
 }
 
 HANDLE lock=CreateMutexW(NULL,FALSE,L"SpotMiniNumPlus");
 if(!lock||GetLastError()==ERROR_ALREADY_EXISTS)return 0;
 update(spotify());UINT_PTR poll=SetTimer(NULL,0,750,NULL);
 MSG msg;
 while(GetMessageW(&msg,NULL,0,0)>0){
  if(msg.message==WM_TIMER&&msg.wParam==poll)update(spotify());
  else if(msg.message==WM_HOTKEY&&bound)press(msg.time);
  else if(msg.message==WM_TIMER&&pending&&msg.wParam==pending){
   KillTimer(NULL,pending);pending=0;if(bound)sendcmd(0);
  }
 }
 return 0;
}

