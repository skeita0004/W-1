#pragma once
#include "GameObject.hpp"

#include "../Game/TestScene.hpp"
#include "../Game/TitleScene.hpp"
#include "../Game/GeneralResultScene.hpp"
#include "../Game/QuickDraw/01PlayScene.hpp"
#include "../Game/ClayShooting/ClayGameScene.hpp"
#include "../Game/ClayShooting/ClearScene.hpp"
#include "../Game/ChickenRace/Game03TitleScene.hpp"
#include "../Game/ChickenRace/Game03PlayScene.hpp"
#include "../Game/ChickenRace/Game03ResultScene.hpp"
#include "../Game/HorseRace/RaceScene.hpp"
#include "../Game/HorseRace/ResultScene.hpp"

#include <array>


//-----------------------------------------------------------
//シーン切り替えを担当するオブジェクト
//-----------------------------------------------------------
class SceneManager : public GameObject
{
public:

	//コンストラクタ
	//引数：parent	親オブジェクト（基本的にゲームマネージャー）
	SceneManager(GameObject* parent);

	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

    //combine用シーンID(Con)
    enum class SceneID : int
    {
        TITLE = 0,
        TEST,
        QUICKDRAW,
        CLAY_PLAY,
        CLAY_RESULT,
        TITLE_03,
        PLAY_03,
        RESULT_03,
        PLAY,
        RESULT,
        GENERAL_RESULT,
        MAX_SCENE_ID
    };

	//シーン切り替え（実際に切り替わるのはこの次のフレーム）
	//引数：next	次のシーンのID
	void ChangeScene(SceneID next);

private:

    // 型の配列として扱う
    using SceneList = std::tuple<
        TitleScene,
        TestScene,
        QuickDrawScene,
        ClayGameScene,
        ClearScene,
        Game03TitleScene,
        Game03PlayScene,
        Game03ResultScene,
        RaceScene,
        ResultScene,
        GeneralResultScene
    >;

    // SceneIDとSceneListの対応付け
    template<SceneID SID>
    using SceneType = std::tuple_element_t<
        static_cast<size_t>(SID),
        SceneList
    >;

    template<SceneID SID>
    GameObject* InstantiateByID(GameObject* _pParent)
    {
        return Instantiate<SceneType<SID>>(_pParent);
    }

    using SceneFactoryFn = GameObject*(SceneManager::*)(GameObject*);

    static inline const size_t sceneNum{static_cast<size_t>(SceneID::MAX_SCENE_ID)};
    static const inline std::array<SceneFactoryFn, sceneNum> sceneTable =
    {
        &SceneManager::InstantiateByID<SceneID::TITLE>,
        &SceneManager::InstantiateByID<SceneID::TEST>,
        &SceneManager::InstantiateByID<SceneID::QUICKDRAW>,
        &SceneManager::InstantiateByID<SceneID::CLAY_PLAY>,
        &SceneManager::InstantiateByID<SceneID::CLAY_RESULT>,
        &SceneManager::InstantiateByID<SceneID::TITLE_03>,
        &SceneManager::InstantiateByID<SceneID::PLAY_03>,
        &SceneManager::InstantiateByID<SceneID::RESULT_03>,
        &SceneManager::InstantiateByID<SceneID::PLAY>,
        &SceneManager::InstantiateByID<SceneID::RESULT>,
        &SceneManager::InstantiateByID<SceneID::GENERAL_RESULT>
    };

    GameObject* InstantiateScene(SceneID _sid,
                                 GameObject* _pParent);

    static const inline SceneID INITIAL_SCENE{SceneID::TITLE};

	SceneID currentSceneID_;	//現在のシーン
	SceneID nextSceneID_;		//次のシーン
};
