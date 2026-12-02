#pragma once
#include "Player.h"

class Camera
{
public:
	Camera();
	void SetCameraPosition(const Vector3& pos);
	void SetCameraTarget(const Vector3& tartget);
	void Update(const Vector3& targetPos);
	void StartShake(float intensity, float duration);

	Vector3 GetForward();
	Vector3 GetRight();
private:
	void UpdateShake();

private:
	Vector3 position; // カメラの位置
	Vector3 target;   // カメラの注視点
	Vector3 offset; // カメラのオフセット
	Vector3 forward; // カメラの前方向ベクトル
	Vector3 right; // カメラの右方向ベクトル
	float distance; // カメラと注視点の距離
	float angleY; // カメラの水平角度
	float angleX; // カメラの垂直角度
	float sensitivity; // マウス感度

	float minAngleX; // 垂直角度の最小値
	float maxAngleX; // 垂直角度の最大値

	float shakeTimer; // カメラの揺れの残り時間
	float shakeDuration; // カメラの揺れの総時間
	float shakeIntensity; // カメラの揺れの強さ
	Vector3 shakeOffset; // カメラの揺れのオフセット
};