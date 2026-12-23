///<summary>
///Player01～Player04の勝利数を管理する。(Con)
///
///使用方法:
///
///勝敗記録:
///WinCount::Win(WinCount::Player::PLAYER01);
///Player01の勝利数を記録する。(Con)
///
///WinCount::Win(WinCount::Player::PLAYER02);
///Player02の勝利数を記録する。(Con)
///
///WinCount::Win(WinCount::Player::PLAYER03);
///Player03の勝利数を記録する。(Con)
///
///WinCount::Win(WinCount::Player::PLAYER04);
///Player04の勝利数を記録する。(Con)
///
///引き分け記録:
///WinCount::Draw();
///双方の引き分けを記録する。
///
///戦績初期化:
///WinCount::Reset();
///全員の戦績を初期化する。(Con)
///
///戦績参照:
///WinCount::player01.win
///WinCount::player01.lose
///WinCount::player01.draw
///
///WinCount::player02.win
///WinCount::player02.lose
///WinCount::player02.draw
///
///WinCount::player03.win
///WinCount::player04.win
///
///各ミニゲームの勝敗判定から呼び出し、
///GeneralResultSceneで累計戦績を表示する。
/// byじぇみに
///</summary>
#pragma once

namespace WinCount
{
    //プレイヤー
    enum class Player
    {
        PLAYER01,
        PLAYER02,
        PLAYER03,
        PLAYER04
    };

    //戦績
    struct Record
    {
        int win = 0;
        int lose = 0;
        int draw = 0;
    };

    inline Record player01;
    inline Record player02;
    inline Record player03;
    inline Record player04;

    //勝敗記録
    inline void Win(Player winner)
    {
        if (winner == Player::PLAYER01)
            player01.win++;
        else if (winner == Player::PLAYER02)
            player02.win++;
        else if (winner == Player::PLAYER03)
            player03.win++;
        else if (winner == Player::PLAYER04)
            player04.win++;
    }

    inline void Win(int playerIndex)
    {
        if (playerIndex < 0 || playerIndex >= 4)
            return;

        Win(static_cast<Player>(playerIndex));
    }

    //引き分け
    inline void Draw()
    {
        player01.draw++;
        player02.draw++;
    }

    //初期化
    inline void Reset()
    {
        player01 = {};
        player02 = {};
        player03 = {};
        player04 = {};
    }
}
