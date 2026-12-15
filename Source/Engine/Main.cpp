#define _CRT_SECURE_NO_WARNINGS

#include <Windows.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>

#include "Direct3D.hpp"
#include "SafeCleaning.hpp"
#include "RootObject.hpp"
#include "Model.hpp"
#include "Image.hpp"
#include "Renderer.hpp"
#include "DeltaTime.hpp"

#include "CameraSet.hpp"

#include "Input.hpp"
#include "Audio.hpp"

#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>

#include <EffekseerVFX.h>

#pragma comment(lib,"Winmm.lib")

using namespace SafeCleaning;

//定数宣言
const wchar_t* WIN_CLASS_NAME = L"SampleGame";	//ウィンドウクラス名


//プロトタイプ宣言
//画面解像度をInitApp内で更新するため、幅と高さを参照渡しにする
HWND InitApp(HINSTANCE hInstance, int& screenWidth, int& screenHeight, int nCmdShow);
LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace
{
    int centerX;
    int centerY;

    //Direct3Dの初期化が完了したかを管理する
    //ウィンドウ表示時に発生するWM_SIZEで、初期化前のResize呼び出しを防ぐ
    bool isDirect3DInitialized = false;

    //F11によるフルスクリーン切り替え状態を管理する
    bool isFullscreen = false;
    DWORD windowedStyle = WS_OVERLAPPEDWINDOW;
    WINDOWPLACEMENT windowedPlacement{sizeof(WINDOWPLACEMENT)};

    //ウィンドウ表示とフルスクリーン表示を切り替える
    void ToggleFullscreen(HWND hWnd)
    {
        if (!isFullscreen)
        {
            //現在のウィンドウ状態（最大化状態を含む）を保存する
            windowedStyle = static_cast<DWORD>(GetWindowLongPtr(hWnd, GWL_STYLE));
            windowedPlacement.length = sizeof(WINDOWPLACEMENT);
            GetWindowPlacement(hWnd, &windowedPlacement);

            //現在のウィンドウがあるモニターの表示領域を取得する
            MONITORINFO monitorInfo{};
            monitorInfo.cbSize = sizeof(MONITORINFO);
            HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
            GetMonitorInfo(monitor, &monitorInfo);

            //ウィンドウ枠を取り除き、モニター全体に広げる
            SetWindowLongPtr(hWnd, GWL_STYLE, windowedStyle & ~WS_OVERLAPPEDWINDOW);
            SetWindowPos(hWnd, HWND_TOP,
                monitorInfo.rcMonitor.left,
                monitorInfo.rcMonitor.top,
                monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left,
                monitorInfo.rcMonitor.bottom - monitorInfo.rcMonitor.top,
                SWP_NOOWNERZORDER | SWP_FRAMECHANGED);

            isFullscreen = true;
        }
        else
        {
            //通常のウィンドウスタイルと、切り替え前の表示状態を復元する
            SetWindowLongPtr(hWnd, GWL_STYLE, windowedStyle);
            SetWindowPlacement(hWnd, &windowedPlacement);
            SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                SWP_NOOWNERZORDER | SWP_FRAMECHANGED);

            isFullscreen = false;
        }
    }
}

// エントリーポイント
int WINAPI WinMain(_In_     HINSTANCE hInstance,
                   _In_opt_ HINSTANCE hPrevInstance,
                   _In_     LPSTR lpCmdLine,
                   _In_     int nCmdShow)
{
    //ShowCursor(FALSE);

    srand((unsigned)time(NULL));
    SetCurrentDirectory(L"Assets");

    //初期化ファイル（setup.ini）から必要な情報を取得
    int screenWidth = GetPrivateProfileInt(L"SCREEN", L"Width", 800, L".\\setup.ini");		//スクリーンの幅
    int screenHeight = GetPrivateProfileInt(L"SCREEN", L"Height", 450, L".\\setup.ini");	//スクリーンの高さ
    int fpsLimit = GetPrivateProfileInt(L"GAME", L"Fps", 60, L".\\setup.ini");				//FPS（画面更新速度）
    int isDrawFps = GetPrivateProfileInt(L"DEBUG", L"ViewFps", 0, L".\\setup.ini");		//キャプションに現在のFPSを表示するかどうか

    //ウィンドウを作成する際に、ディスプレイ解像度を取得してscreenWidthとscreenHeightを更新する
    HWND hWnd = InitApp(hInstance, screenWidth, screenHeight, nCmdShow);

    //フルスクリーンの解像度に合わせて画面中央座標を更新する
    centerX = screenWidth / 2;
    centerY = screenHeight / 2;

    //Direct3D準備
    Direct3D::Initialize(hWnd, screenWidth, screenHeight);

    //Direct3Dの初期化が完了したことを記録する
    isDirect3DInitialized = true;

    Renderer::Initialize();

    DeltaTime::Initialize();

    //カメラを準備
    CameraSet::Initialize();
    CameraSet::SetCurrent(CameraSet::hNormalCamera);

    //入力処理（キーボード、マウス、コントローラー）の準備
    Input::Initialize(hWnd);

    //オーディオ（効果音）の準備
    Audio::Initialize();

    EffekseerLib::gEfk = new EffekseerLib::EffekseerManager;
    EffekseerLib::gEfk->Initialize(Direct3D::pDevice_, Direct3D::pContext_);

#pragma region ImGuiInitialize
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags or_eq ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags or_eq ImGuiConfigFlags_ViewportsEnable;
    io.ConfigFlags or_eq ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags or_eq ImGuiConfigFlags_NavEnableGamepad;
    io.ConfigViewportsNoAutoMerge = true;
    io.ConfigViewportsNoTaskBarIcon = true;

    ImGui_ImplWin32_Init(hWnd);
    ImGui_ImplDX11_Init(Direct3D::pDevice_, Direct3D::pContext_);
#pragma endregion

    //ルートオブジェクト準備
    //すべてのゲームオブジェクトの親となるオブジェクト
    RootObject* pRootObject = new RootObject();
    pRootObject->Initialize();


    //メッセージループ（何か起きるのを待つ）
    MSG msg;
    ZeroMemory(&msg, sizeof(msg));
    while (msg.message != WM_QUIT)
    {
        //メッセージあり（こっちが優先）
        if (PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        //メッセージなし（ここでゲームの処理）
        else
        {
            //時間計測
            timeBeginPeriod(1);	//時間計測の制度を上げる
            static int FPS = 0;								//画面更新回数のカウンタ
            static DWORD lastFpsResetTime = timeGetTime();	//最後にキャプションにFPSを表示した
            static DWORD lastUpdateTime = timeGetTime();	//最後に画面を更新した時間
            DWORD nowTime = timeGetTime();					//現在の時間

            //キャプションに現在のFPSを表示する
            if (isDrawFps)
            {
                if (nowTime - lastFpsResetTime > 1000)
                {
                    //FPSの値を表示
#ifdef _DEBUG
                    wchar_t string[16];
                    wsprintf(string, L"FPS:%d", FPS);
                    SetWindowText(GetActiveWindow(), string);
                    FPS = 0;
                    lastFpsResetTime = nowTime;
#endif // DEBUG
                }
            }

            double deltaTime = nowTime - lastUpdateTime;
            if ((deltaTime * fpsLimit) > 1000.0f)
            {
                ImGui_ImplDX11_NewFrame();
                ImGui_ImplWin32_NewFrame();
                ImGui::NewFrame();

                //時間計測関連
                lastUpdateTime = nowTime;
                FPS++;						//画面更新回数をカウントする

                DeltaTime::Refresh();

                //入力（キーボード、マウス、コントローラー）情報を更新
                Input::Update();

                //全オブジェクトの更新処理
                pRootObject->UpdateSub();

                // 現在設定されているカメラの更新
                CameraSet::GetCurrent()->Update();

                //エフェクトの更新
                EffekseerLib::gEfk->Update(deltaTime / 1000);

                Direct3D::BeginDraw();

                pRootObject->DrawSub();

                // エフェクト描画
                EffekseerLib::gEfk->Draw();

                // ImGui描画 TODO:ウィンドウ外にも出せるようにしろ
                ImGui::Render();
                ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
                ImGui::UpdatePlatformWindows();
                ImGui::RenderPlatformWindowsDefault();

                Direct3D::EndDraw();

                Sleep(1);
            }
            timeEndPeriod(1);	//時間計測の制度を戻す
        }
    }

    Audio::AllRelease();
    Model::AllRelease();
    Image::AllRelease();
    pRootObject->ReleaseSub();
    SafeDelete(pRootObject);
    Direct3D::Release();

    CameraSet::Release();

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    ShowCursor(TRUE);

    return 0;
}


//ウィンドウの作成
HWND InitApp(HINSTANCE hInstance, int& screenWidth, int& screenHeight, int nCmdShow)
{
    //起動時のウィンドウサイズはsetup.iniの値を使用する

    //ウィンドウクラス（設計図）を作成
    WNDCLASSEX wc;
    wc.cbSize = sizeof(WNDCLASSEX);					//この構造体のサイズ
    wc.hInstance = hInstance;						//インスタンスハンドル
    wc.lpszClassName = WIN_CLASS_NAME;				//ウィンドウクラス名
    wc.lpfnWndProc = WndProc;						//ウィンドウプロシージャ
    wc.style = CS_VREDRAW | CS_HREDRAW;				//スタイル（デフォルト）
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);	//アイコン
    wc.hIconSm = LoadIcon(nullptr, IDI_WINLOGO);	//小さいアイコン
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);	//マウスカーソル
    wc.lpszMenuName = nullptr;						//メニュー（なし）
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);	//背景（白）
    RegisterClassEx(&wc);

    //ウィンドウサイズの計算
    //通常表示時にタイトルバーとウィンドウ枠を含めて指定サイズになるように調整する
    RECT winRect = {0, 0, screenWidth, screenHeight};
    AdjustWindowRect(&winRect, WS_OVERLAPPEDWINDOW, FALSE);

    //タイトルバーに表示する内容
    wchar_t caption[64];
    GetPrivateProfileString(L"SCREEN", L"Caption", L"***", caption, 64, L".\\setup.ini");

    //通常のウィンドウとして作成する
    HWND hWnd = CreateWindow(
        WIN_CLASS_NAME,					//ウィンドウクラス名
        caption,						//タイトルバーに表示する内容
        WS_OVERLAPPEDWINDOW,				//通常のウィンドウ枠
        0,								//表示位置左
        0,								//表示位置上
        screenWidth,					//ディスプレイ幅
        screenHeight,					//ディスプレイ高さ
        nullptr,						//親ウインドウ（なし）
        nullptr,						//メニュー（なし）
        hInstance,						//インスタンス
        nullptr							//パラメータ（なし）
    );

    //起動時は通常のウィンドウ状態で最大化する
    ShowWindow(hWnd, SW_MAXIMIZE);
    UpdateWindow(hWnd);

    //最大化後のクライアント領域サイズを取得し、Direct3Dの初期化サイズに反映する
    RECT clientRect{};
    GetClientRect(hWnd, &clientRect);
    screenWidth = clientRect.right - clientRect.left;
    screenHeight = clientRect.bottom - clientRect.top;

    return hWnd;
}


//ウィンドウプロシージャ（何かあった時によばれる関数）
LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd,
                                                                 UINT msg,
                                                                 WPARAM wParam,
                                                                 LPARAM lParam);
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
    {
        return true;
    }

    switch (msg)
    {
        //F11キーでウィンドウ表示とフルスクリーン表示を切り替える
        case WM_KEYDOWN:
            if (wParam == VK_F11 && !(lParam & (1LL << 30)))
            {
                ToggleFullscreen(hWnd);
                return 0;
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

            //ウィンドウサイズ変更ズレ対応<<
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED)
            {
                //Direct3D初期化後に届いたサイズ変更メッセージだけResizeする
                if (isDirect3DInitialized)
                {
                    Direct3D::Resize(LOWORD(lParam), HIWORD(lParam));
                }

                //画面中央座標を現在のクライアントサイズに合わせて更新する
                centerX = LOWORD(lParam) / 2;
                centerY = HIWORD(lParam) / 2;

            }
            return 0;

        case WM_MOUSEMOVE:
            Input::SetMousePosition(LOWORD(lParam), HIWORD(lParam));

            //SetCursorPos(centerX, centerY);

            return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}
