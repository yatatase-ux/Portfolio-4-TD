# 4

## 設計

### プロジェクト構成

| プロジェクト | 場所 | 種類 | 役割 |
|---|---|---|---|
| 4 | `GameProject/` | アプリケーション | ゲーム本体。ゲームでしか使わない戦闘ロジック（チーム・拠点・勝敗・魂・出撃枠）もここに置く |
| Common | `Common/` | 共有アイテムプロジェクト（`.vcxitems`） | **ゲームとツールの両方で使うものだけ**を置く。単独ではビルドされず、参照したプロジェクトの一部としてコンパイルされる |

DxLib は `DxLib/` に置き、両プロジェクトで共有する。

### フィルター構成

```
Common（ゲームとツールの両方で使う）
├─ Core       … DxLib を使わない
│   ├─ System   … IntXY.h / FloatXY.h / Tick.h
│   └─ Unit     … UnitData.h / UnitDataBase / Unit
└─ Dx         … DxLib を使う
    └─ KeyAction.h / Shape / Text

4（ゲームだけで使う）
├─ Scene\30 - InGame\Battle     … DxLib を使わない、ゲーム専用の戦闘ロジック
│   ├─ Field    … BattleField（戦場全体・勝敗）
│   ├─ Team     … Team / Tower.h
│   └─ Deploy   … 魂・出撃枠
├─ Scene      … シーン管理、入力の受け取り、描画
└─ System     … main & Loop、WindowSize.h、ScreenConvert.h
```

- `Common/` と `GameProject/` の中は実際のフォルダを分けておらず、フィルターのみで分けている
- **Common に入れるかどうかは「ツールでも使うか」で決める。** ゲームでしか使わないものは、戦闘に関係するものでも 4 に置く。ツールで必要になったら、そのときに Common へ移す

### 依存ルール

| 場所 | include してよいもの |
|---|---|
| Common\Core | Common\Core、C++ 標準ライブラリ |
| Common\Dx | Common\Core、DxLib |
| 4\Scene\30 - InGame\Battle | 4\Scene\30 - InGame\Battle、Common\Core、C++ 標準ライブラリ |
| 4\Scene / 4\System | すべて |

```
Scene / System ──→ 4\Scene\30 - InGame\Battle ──→ Common\Core
      │                              ↑
      └──────────→ Common\Dx ────────┘
                       │
                       └──→ DxLib
```

- 理由：最初は 2D で作り、後から描画を 3D モデルに差し替える予定のため。描画が戦闘ロジックに混ざっていると、差し替えのたびに戦闘ロジックまで直すことになる。また、ツールで描画なしに戦闘を回すとき、描画が混ざっていると重くなる
- 確認方法：4\Battle と Common\Core のファイルを「DxLib」「KeyAction」「Shape」「Text.h」「Scene」で検索して、引っかからないこと
- **ゲームとツールで「倒すまでの時間」をそろえるため、攻撃・移動・ノックバックのルールは Unit の中に書く。** Team / BattleField にあるルール（1tick の処理順：攻撃を決める → ダメージを反映 → 移動、ノックバック中の相手は狙わない）は、ツールを作るときに同じにするか、Common に出すかを決める

```
Scene / System ──→ Battle ──→ Core
      │                        ↑
      └──────────→ Dx ─────────┘
                   │
                   └──→ DxLib
```

- 理由：最初は 2D で作り、後から描画を 3D モデルに差し替える予定のため。描画が Battle に混ざっていると、差し替えのたびに戦闘ロジックまで直すことになる。また、エディタで描画なしに戦闘を大量に回す（シミュレーション）とき、描画が混ざっていると重くなる
- 確認方法：Battle のファイルを「DxLib」「KeyAction」「Shape」「Text.h」で検索して、引っかからないこと（Core と Dx はフィルターだけで分けているため、DxLib だけでなく Dx のファイル名でも検索する）

### 開発メモ

- **インクルードパス**：DxLib のパスは `$(SolutionDir)DxLib;%(AdditionalIncludeDirectories)` と書く。`%(AdditionalIncludeDirectories)` がないと、Common が追加する自分のフォルダへのパスが上書きされて消える。ツールのプロジェクトを作るときも同じ書き方にする
- **ファイル名**：C/C++ の標準ヘッダーと同じ名前（`string.h`、`math.h`、`time.h`、`memory.h` など）を付けない。Windows は大文字と小文字を区別しないため、`String.h` が標準の `<string.h>` より先に見つかり、大量のエラーになった（現在は `Text.h` に改名済み）