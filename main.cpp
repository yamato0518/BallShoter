#include "ConstantData.h"
#include "Application.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    ChangeWindowMode(TRUE);
    SetGraphMode(WINDOW_W, WINDOW_H, WINDOW_D);
    if (DxLib_Init() == -1) return -1;
	SetDrawScreen(DX_SCREEN_BACK);

	SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

	Application* applicaion = new Application();

	
	applicaion->Initialize();
	applicaion->Loop();

    DxLib_End();
	SoundManager::Instance().Finalize();
    return 0;
}