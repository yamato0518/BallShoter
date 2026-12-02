#pragma once

class ProceduralSound
{
public:
	//打撃・コンボ音の生成
	static int CreateHitSound(float durationSec = 0.15f, float startFreq = 520.0f, float endFreq = 260.0f);

	//近接スイング音の生成
	static int CreateSwingSound(float durationSec = 0.18f);

	//壁激突・撃破音の生成
	static int CreateImpactSound(float durationSec = 0.25f);

private:
	template<typename Func>
	static int CreateWaveHandle(float durationSec, Func sampleGenerator)
	{
		const int sampleRate = 44100;
		const int totalSamples = static_cast<int>(sampleRate * durationSec);

		//DxLinのソフトサウンドを生成
		int softHandle = MakeSoftSound1Ch16Bit44KHz(totalSamples);
		if (softHandle == -1) return -1;

		mt19937 rng(42);
		uniform_real_distribution<float> noiseDist(-1.0f, 1.0f);

		for (int i = 0; i < totalSamples; i++)
		{
			float t = static_cast<float>(i) / sampleRate;
			float progress = static_cast<float>(i) / totalSamples;
			float noise = noiseDist(rng);

			float value = sampleGenerator(t, progress, noise);
			if (value > 1.0f) value = 1.0f;
			if (value < -1.0f) value = -1.0f;
			int pcm16 = static_cast<int>(value * 32767.0f);

			WriteSoftSoundData(softHandle, i, pcm16, 0);
		}

		int soundHandle = LoadSoundMemFromSoftSound(softHandle);
		DeleteSoftSound(softHandle);

		return soundHandle;
	};
};