# M5 MIDI Heartopia - MIDI to USB Keyboard Converter

*[English](README.md) | 日本語*

![Photo](photo.jpg)

M5Stack ベースの MIDI to USB キーボードコンバーターで、MIDI 音符入力をキーボードのキー入力に変換します。

> [!IMPORTANT]
> これは非公式のサードパーティプロジェクトであり、XD Entertainment Pte Ltd とは関係がなく、同社によって承認されたり、スポンサーされたりしているものではありません。このプロジェクトは、ゲームソフトウェアと相互作用したり変更したりするものではありません。これは、MIDI 入力を標準的なキーボード出力に変換する、一般的な用途のためのハードウェアコントローラーです。ユーザーは、適用されるすべての利用規約に準拠していることを確認する責任があります。

## 機能

- **コントローラータイプ**: USB キーボード
- **MIDI 音符マッピング**: MIDI 音符をキーボードキーにマッピング
- **設定メニューシステム**: Button B で設定をナビゲート、Button A/C で値を調整
- **マッピング切り替え**: 複数の異なるキーボードマッピング
- **基準音設定 (トランスポーズ)**: オクターブ単位 (C1-C5) で基準音を設定でき、異なる鍵盤の範囲で演奏可能
- **拡張モード**: 範囲外の鍵盤も演奏可能な範囲にフォールディング
- **サスティンペダル対応**: MIDI サスティンペダル (CC64) に対応し、持続音の演奏が可能

## ハードウェア要件

- M5Stack CoreS3
- Unit MIDI (https://docs.m5stack.com/en/unit/Unit-MIDI)
  - または MIDI Unit for GROVE by necobit (https://necobit.booth.pm/items/5806265)

## 接続図

```mermaid
graph TD
    A[MIDI 音源デバイス<br/>🎹 キーボード/コントローラー]
    B[MIDI Unit]
    C[M5Stack デバイス<br/>🖥️]
    D[ターゲットデバイス<br/>💻 Android/iOS]

    A ---|MIDI ケーブル| B
    B ---|GROVE ケーブル| C
    C ---|USB ケーブル| D

    style A fill:#e1f5fe
    style B fill:#f3e5f5
    style C fill:#e8f5e8
    style D fill:#fff3e0
```

### 接続詳細

- MIDI 音源 (キーボード、コントローラーなど) を標準 MIDI ケーブルで MIDI Unit に接続
- MIDI Unit を GROVE ケーブルで M5Stack の内蔵 GROVE ポートに接続
- M5Stack を USB ケーブルでターゲットデバイスに接続

## インストール

1. [PlatformIO](https://platformio.org/) をインストール
2. このリポジトリをクローン
3. **重要**: アップロード前に M5Stack デバイスをダウンロードモードにする必要があります (https://docs.m5stack.com/en/core/CoreS3 を参照)
4. M5Stack デバイスにビルドしてアップロード

## ビルド環境

- `M5Stack-CoreS3-USB-KEYBOARD` - M5Stack CoreS3 で USB キーボード

## ビルドとアップロード

```bash
# ビルド
pio run -e M5Stack-CoreS3-USB-KEYBOARD

# デバイスにアップロード
pio run -t upload -e M5Stack-CoreS3-USB-KEYBOARD

# シリアル出力を監視
pio device monitor

# クリーンビルド
pio run -t clean
```

## 使用方法

### 基本操作

1. **ハードウェアセットアップ**: MIDI Unit を M5Stack の GROVE PORT.A に接続
   - M5Stack Basic: RX=22, TX=21
   - M5Stack Core2: RX=33, TX=32
   - M5Stack CoreS3: RX=1, TX=2
2. **電源オン**
3. **キーボード接続**: M5Stack を USB ケーブルでターゲットデバイスに接続

### コントロール

- **Button A**: 現在の設定値を減少 (設定が選択されている時)
- **Button B**: 設定項目を切り替え (None → Mapping → Base Note → Expand → Sustain → None...)
- **Button C**: 現在の設定値を増加 (設定が選択されている時)

#### 設定メニュー

- 初期状態 - A/C ボタンは無効、B ボタンを押して設定を選択
- **Mapping**: A/C ボタンでマッピングモード (1-2) を切り替え
- **Base note**: 基準音を設定 - A/C ボタンでオクターブ単位 (C1-C5) で調整
- **Expand**: A/C ボタンで拡張モード (ON/OFF) を切り替え - ON の場合、範囲外の鍵盤も演奏可能な範囲にフォールディング
- **Sustain**: A/C ボタンでサスティンモード (ON/OFF) を切り替え - ON の場合、MIDI サスティンペダル (CC64) が有効になります

### MIDI 音符マッピング

システムは 37 の MIDI 音符 (3 オクターブ+1) をキーボードキーにマッピングします:

- **音符範囲**: 標準は C3 から C6 (MIDI ノート 48-84)
- **マッピング**: 15, 22 キーまたは 22 キー (半音あり) のマッピング
- **基準音**: オクターブ単位で基準音を設定して鍵盤の範囲をシフト
- **拡張モード**: ON の場合、範囲外の鍵盤も演奏可能な範囲にフォールディング

## 互換性

### USB キーボード

- **テスト済みデバイス**: Android 16: Google Pixel 7a, iOS 26: Apple iPad (10th gen.)

### 互換性まとめ

| デバイス | USB キーボード |
|--------|--------------|
| Android 16: Google Pixel 7a | ✅ |
| iOS 26: Apple iPad (10th gen.) | ✅ |

> [!NOTE]
> iPad では遅延が発生する場合があります。

## 謝辞

このプロジェクトは、おにぎり ([@onigiri-uma2](https://github.com/onigiri-uma2)) さんによる以下の作品にインスパイアされ、参考にさせていただきました:

- [Midi2XInput](https://github.com/onigiri-uma2/Midi2XInput)
- [Midi2Switch](https://github.com/onigiri-uma2/Midi2Switch)

このプロジェクトを可能にするのに役立った貴重な洞察と実装に感謝します！

## 商標

以下の商標および登録商標は、それぞれの所有者の財産です:

- M5Stack® は、M5Stack Technology Co., Ltd. の商標です。
- PlatformIO® は、PlatformIO Labs の商標です
- Apple®、iOS®、および iPad® は、Apple Inc. の商標です。
- Microsoft® および Windows® は、Microsoft Corporation の商標です
- Android® および Google Pixel® は、Google LLC の商標です

このプロジェクトは、上記に記載された商標所有者のいずれとも関係がなく、承認されていません。

## ライセンス

このプロジェクトはオープンソースです。詳細はライセンスファイルをご覧ください。
