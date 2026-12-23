#include "01Ground.hpp"
#include "Model.hpp"
#include "Input.hpp"

//コンストラクタ
QuickDrawGround::QuickDrawGround(GameObject * parent)
	:GameObject(parent, "QuickDrawGround"), hModel_(-1), hTumbleweed_(-1)
{
}

//デストラクタ
QuickDrawGround::~QuickDrawGround()
{
}

//初期化
void QuickDrawGround::Initialize()
{
	//モデルデータのロード
	hModel_ = Model::Load("Model/QuickDraw/Game01_Bg00.fbx");
	transform_.scale = XMFLOAT3(15.0f, 0.01f, 5.0f);
    transform_.rotate = XMFLOAT3(0.0f, 0.0f, 0.0f);	
	assert(hModel_ >= 0);

	//タンブルウィード
	hTumbleweed_ = Model::Load("Model/QuickDraw/Tumbleweed02.fbx");
	assert(hTumbleweed_ >= 0);
	tumbleweedTransform_.scale = XMFLOAT3(2.0f, 2.0f, 2.0f);
	tumbleweedTransform_.position = XMFLOAT3(0.0f, 1.0f, 0.0f);
	tumbleweedTransform_.rotate = XMFLOAT3(0.0f, 0.0f, 0.0f);
}

//更新
void QuickDrawGround::Update()
{
}

//描画
void QuickDrawGround::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Renderer::Draw(hModel_);

	//タンブルウィード
	Model::SetTransform(hTumbleweed_, tumbleweedTransform_);
	Renderer::Draw(hTumbleweed_);
}

//開放
void QuickDrawGround::Release()
{
}


