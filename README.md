# 4

## 設計

### プロジェクト構成

| プロジェクト | 場所 | 種類 | 役割 |
|---|---|---|---|
| 4 | `GameProject/` | アプリケーション | ゲーム本体 |
| Common | `Common/` | 共有アイテムプロジェクト（`.vcxitems`） | ゲームとツールの両方で使うコード。単独ではビルドされず、参照したプロジェクトの一部としてコンパイルされる |
| （ツール：予定） | `ToolProject/` | アプリケーション | ユニットエディタ／シミュレーション |

DxLib は `DxLib/` に置き、両プロジェクトで共有する。

### フィルター構成

```
Common
├─ Core     … DxLib を使わない。Battle から使ってよい
│   ├─ Battle   … 戦闘ロジック（位置・HP・攻撃・勝敗）
│   └─ IntXY.h / FloatXY.h
└─ Dx       … DxLib を使う。Battle から使ってはいけない
    └─ KeyAction.h / Shape / Text

4
├─ Scene    … シーン管理、入力の受け取り、描画
└─ System   … ゲーム専用（main & Loop、WindowSize.h）
```

`Common/` の中は実際のフォルダを分けておらず、Core と Dx はフィルターのみ。

### 依存ルール

**Battle が include してよいのは `Common\Core` と C++ 標準ライブラリだけ。**

| 場所 | include してよいもの |
|---|---|
| Common\Core（Battle を含む） | Common\Core、C++ 標準ライブラリ |
| Common\Dx | Common\Core、DxLib |
| 4（Scene / System） | すべて |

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
