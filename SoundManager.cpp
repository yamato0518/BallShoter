#include "SoundManager.h"

void SoundManager::Initialize()
{
	//プロシージャル波形を生成し、多重再生用にハンドルを確保
	int baseSwing = ProceduralSound::CreateSwingSound(0.16f);
	int baseHit = ProceduralSound::CreateHitSound(0.14f, 540.0f, 320.0f);
	int baseInpact = ProceduralSound::CreateImpactSound(0.22f);

	swingPool.Init(baseSwing, 3);
	hitPool.Init(baseHit, 8);
	impactPool.Init(baseInpact, 6);
}

void SoundManager::Finalize()
{
	swingPool.Release();
	hitPool.Release();
	impactPool.Release();
}

void SoundManager::PlaySESwing()
{
	int h = swingPool.GetNextHandle();
	if (h == -1) return;

	int randomPitch = 43000 + GetRand(2500);
	SetFrequencySoundMem(randomPitch, h);
	ChangeVolumeSoundMem(180, h);
	PlaySoundMem(h, DX_PLAYTYPE_BACK);
}

void SoundManager::PlaySEMeleeHit()
{
	int h = hitPool.GetNextHandle();
	if (h == -1) return;

	SetFrequencySoundMem(44100, h);
	ChangeVolumeSoundMem(220, h);
	PlaySoundMem(h, DX_PLAYTYPE_BACK);
}

void SoundManager::PlaySEChainHit(int chainCount)
{
	int h = hitPool.GetNextHandle();
	if (h == -1) return;

	int clampedChain = min(chainCount, 10);
	int freq = 44100 + (clampedChain * 4200);

	SetFrequencySoundMem(freq, h);
	ChangeVolumeSoundMem(235, h);
	PlaySoundMem(h, DX_PLAYTYPE_BACK);
}

void SoundManager::PlaySEWallImpact(float impactSpeed)
{
	int h = impactPool.GetNextHandle();
	if (h == -1) return;

	float ratio = clamp((impactSpeed - 100.0f) / 600.0f, 0.2f, 1.0f);
	int volume = static_cast<int>(120 + 135 * ratio);
	int freq = static_cast<int>(38000 + 12000 * ratio);

	SetFrequencySoundMem(freq, h);
	ChangeVolumeSoundMem(volume, h);
	PlaySoundMem(h, DX_PLAYTYPE_BACK);
}