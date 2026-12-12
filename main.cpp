#include "ConstantData.h"
#include "Application.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

#ifdef NDEBUG
	char exePath[MAX_PATH];
	GetModuleFileNameA(nullptr, exePath, MAX_PATH);
	string dir(exePath);
	dir = dir.substr(0, dir.find_last_of("\\/"));
	SetCurrentDirectoryA(dir.c_str());
#endif
	SetOutApplicationLogValidFlag(FALSE);
	SetAlwaysRunFlag(TRUE);
	SetMainWindowText("Ball Shooter");

    ChangeWindowMode(TRUE);
    SetGraphMode(WINDOW_W, WINDOW_H, WINDOW_D);
    if (DxLib_Init() == -1) return -1;
	SetDrawScreen(DX_SCREEN_BACK);

	SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

	bool ok = false;
	{
		auto app = make_unique<Application>();
		ok = app->Initialize();
		if (ok)
		{
			app->Loop();
		}
	}

	if (ok)
	{
		SoundManager::Instance().Finalize();
	}

    DxLib_End();
    return ok ? 0 : -1;
}