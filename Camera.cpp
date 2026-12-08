#include "Camera.h"
#include "Player.h"


Camera::Camera()
{
	distance = 200.0f; // カメラと注視点の距離を設定
	angleX = 0.0f; // カメラの垂直角度を初期化
	angleY = 0.0f; // カメラの水平角度を初期化


	position = { 0.0f, 100.0f, -200.0f }; // カメラの初期位置を設定
	target = { 0.0f, 0.0f, 0.0f }; // カメラの注視点を設定
	
	sensitivity = 0.003f; // マウス感度を設定
	maxAngleX = 1.2f; // 垂直角度の最大値を設定
	minAngleX = -0.2f; // 垂直角度の最小値を設定

	shakeTimer = 0.0f; // カメラの揺れの残り時間を初期化
	shakeDuration = 0.0f; // カメラの揺れの総時間を初期化
	shakeIntensity = 0.0f; // カメラの揺れの強さを初期化
	shakeOffset = { 0.0f, 0.0f, 0.0f }; // カメラの揺れのオフセットを初期化
}

void Camera::SetCameraPosition(const Vector3& pos)
{
	position = pos; // カメラの位置を更新
}

void Camera::SetCameraTarget(const Vector3& target)
{
	this->target = target; // カメラの注視点を更新
}

void Camera::Update(const Vector3& targetPos)
{
	//現在のマウス座標を取得
	int currentMouseX, currentMouseY;
	GetMousePoint(&currentMouseX, &currentMouseY);

	int centerX = WINDOW_W / 2;
	int centerY = WINDOW_H / 2;

	//マウスの移動量を計算
	int deltaX = currentMouseX - centerX;
	int deltaY = currentMouseY - centerY;

	SetMousePoint(centerX, centerY); // マウスを画面中央に戻す
	SetMouseDispFlag(FALSE); // マウスポインタを非表示にする

	

	//マウスの移動量に応じてカメラの角度を更新
	angleY += deltaX * sensitivity; // 水平方向の角度を更新
	angleX += deltaY * sensitivity; // 垂直方向の角度を更新

	//角度の制限
	if (angleX < minAngleX) angleX = minAngleX;
	if (angleX > maxAngleX) angleX = maxAngleX;

	//極座標からデカルト座標に変換してカメラの位置を計算
	float cosPitch = cosf(angleX);
	float sinPitch = sinf(angleX);
	float cosYaw = cosf(angleY);
	float sinYaw = sinf(angleY);

	target = targetPos + Vector3{ 0.0f, 20.0f ,0.0f }; // 注視点をプレイヤーの位置に設定（高さを調整）

	//相対座標の計算
	Vector3 offset;
	offset.y = distance * sinPitch;
	offset.x = -distance * cosPitch * sinYaw;
	offset.z = -distance * cosPitch * cosYaw;

	position = target + offset;
	
	//DxLibのカメラ設定関数を呼び出す
	VECTOR cameraPos = VGet(position.x, position.y, position.z);
	VECTOR cameraTarget = VGet(target.x, target.y, target.z);
	SetCameraPositionAndTarget_UpVecY(cameraPos, cameraTarget);


}

Vector3 Camera::GetForward()
{
	forward.x = sinf(angleY);
	forward.z = cosf(angleY);

	return forward;
}

Vector3 Camera::GetRight()
{
	right.x = cosf(angleY);
	right.z = -sinf(angleY);

	return right;
}

void Camera::StartShake(float intensity, float duration)
{
	if (shakeTimer > 0.0f && shakeIntensity > intensity) return;

	shakeIntensity = intensity;
	shakeDuration = duration;
	shakeTimer = duration;
}

void Camera::UpdateShake()
{
	if (shakeTimer <= 0.0f)
	{
		shakeOffset = { 0.0f, 0.0f, 0.0f };
		return;
	}

	shakeTimer -= DELTA_TIME;
	if (shakeTimer < 0.0f) shakeTimer = 0.0f;

	float progress = (shakeDuration > 0.0f) ? (shakeTimer / shakeDuration) : 0.0f;
	float currentPower = shakeIntensity * progress;

	auto randFloat = []()-> float{
		return static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 2.0f - 1.0f;
		};

	shakeOffset.x = randFloat() * currentPower;
	shakeOffset.y = randFloat() * currentPower * 0.7f;
	shakeOffset.z = randFloat() * currentPower;
}