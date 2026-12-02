#include "ProceduralSound.h"

int ProceduralSound::CreateHitSound(float durationSec, float startFreq, float endFreq)
{
	return CreateWaveHandle(durationSec, [=](float t, float progress, float) -> float {
		//ŽžŠÔŒo‰ß‚ÅŽü”g”‚ð•Ï‰»‚³‚¹‚é
		float freq = startFreq + (endFreq - startFreq) * progress;
		float wave = sin(2.0f * 3.14159265f * freq * t);
		//‹}‘¬‚ÉŒ¸Š‚³‚¹‚é
		float envelope = pow(1.0f - progress, 2.5f);
		return wave * envelope * 0.8f;
	});
}

int ProceduralSound::CreateSwingSound(float durationSec)
{
	return CreateWaveHandle(durationSec, [](float, float progress, float noise) -> float {
		float envelope = sin(3.14159265f * progress);
		return noise * envelope * 0.5f;
	});
}

int ProceduralSound::CreateImpactSound(float durationSec)
{
	return CreateWaveHandle(durationSec, [](float t, float progress, float noise) ->float {
		float freq = 140.0f * (1.0f - progress * 0.7f);
		float square = (sin(2.0f * 3.14159265f * freq * t) >= 0.0f) ? 1.0f : -1.0f;
		float envelope = pow(1.0f - progress, 2.0f);
		return (square * 0.5f + noise * 0.5f) * envelope * 0.7f;
	});
}

