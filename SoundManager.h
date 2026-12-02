#pragma once
#include "ProceduralSound.h"

class SoundManager
{
public:
	static SoundManager& Instance()
	{
		static SoundManager instance;
		return instance;
	}

	void Initialize(); //初期化
	void Finalize(); //終了解放

	//各種SE再生関数
	void PlaySESwing();
	void PlaySEMeleeHit();
	void PlaySEChainHit(int chainCount);
	void PlaySEWallImpact(float impactSpeed);

private:
	SoundManager() = default;
	~SoundManager() = default;

	//多重再生用のリングバッファ構造
	struct SoundPool
	{
		vector<int> handles;
		size_t nextIndex = 0;

		void Init(int baseHandle, int poolSize)
		{
			handles.clear();
			if (baseHandle == -1) return;
			handles.push_back(baseHandle);
			
			for (int i = 1; i < poolSize; i++)
			{
				handles.push_back(DuplicateSoundMem(baseHandle));
			}
		}

		int GetNextHandle()
		{
			if (handles.empty()) return -1;
			int h = handles[nextIndex];
			nextIndex = (nextIndex + 1) % handles.size();
			return h;
		}

		void Release()
		{
			for (int h : handles)
			{
				if (h != -1) DeleteSoundMem(h);
			}
			handles.clear();
		}
	};

	SoundPool swingPool;
	SoundPool hitPool;
	SoundPool impactPool;
};