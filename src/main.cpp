// AMAX native Windows desktop host using Microsoft Edge WebView2.
#include <windows.h>
#include <wrl.h>
#include <WebView2.h>
#include <string>
using namespace Microsoft::WRL;
static ComPtr<ICoreWebView2Controller> g_controller;
static ComPtr<ICoreWebView2> g_webview;
static HWND g_hwnd=nullptr;
static std::wstring ExeFolder(){wchar_t p[MAX_PATH];GetModuleFileNameW(nullptr,p,MAX_PATH);std::wstring s(p);return s.substr(0,s.find_last_of(L"\\/"));}
static LRESULT CALLBACK WndProc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(m==WM_SIZE&&g_controller){RECT r;GetClientRect(h,&r);g_controller->put_Bounds(r);return 0;}
 if(m==WM_DESTROY){PostQuitMessage(0);return 0;} return DefWindowProcW(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE i,HINSTANCE,LPWSTR,int show){
 CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
 WNDCLASSEXW wc={sizeof(wc)};wc.lpfnWndProc=WndProc;wc.hInstance=i;wc.lpszClassName=L"AMAXWindow";
 wc.hIcon=LoadIconW(i,MAKEINTRESOURCEW(1));wc.hIconSm=LoadIconW(i,MAKEINTRESOURCEW(1));wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH);
 RegisterClassExW(&wc);
 g_hwnd=CreateWindowExW(0,L"AMAXWindow",L"AMAX",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,420,880,nullptr,nullptr,i,nullptr);
 if(!g_hwnd){CoUninitialize();return 1;} ShowWindow(g_hwnd,show);
 CreateCoreWebView2EnvironmentWithOptions(nullptr,nullptr,nullptr,
 Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>([](HRESULT,ICoreWebView2Environment* env)->HRESULT{
  if(!env)return E_FAIL;
  return env->CreateCoreWebView2Controller(g_hwnd,Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>([](HRESULT,ICoreWebView2Controller* c)->HRESULT{
   if(!c)return E_FAIL;g_controller=c;g_controller->get_CoreWebView2(&g_webview);RECT r;GetClientRect(g_hwnd,&r);g_controller->put_Bounds(r);
   std::wstring p=ExeFolder()+L"\\AMAX.html";std::wstring u=L"file:///"+p;for(auto& ch:u)if(ch==L'\\')ch=L'/';return g_webview->Navigate(u.c_str());
  }).Get());
 }).Get());
 MSG msg;while(GetMessageW(&msg,nullptr,0,0)){TranslateMessage(&msg);DispatchMessageW(&msg);}CoUninitialize();return 0;
}
