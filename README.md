# 4

## 設計

### 構成

| フィルター | 役割                                 |
|------------|--------------------------------------|
|   Battle   | 戦闘ロジック（位置・HP・攻撃・勝敗） |
|   Scene    | シーン管理、入力の受け取り           |
|   System   | 共通の基盤（IntXY / FloatXY など）   | 

### 依存ルール

```
Scene → View → Battle → System
```

- Battle は DxLib・Scene・View を include しない
- 理由：DxLib等をインクルードすると、ツール（別プロジェクト）で使えなくなるから
- 確認方法：Battle のファイルを「DxLib」で検索して、引っかからないこと