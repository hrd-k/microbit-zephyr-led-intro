# Windowsで始める micro:bit＋Zephyr RTOS開発環境：LEDを光らせるまで

はらけん工房の入門記事用の教材です。micro:bit v2 の表面にある25個のLEDのうち、中央の1点だけを光らせます。ビルド済みHEXは入っていません。自分でプログラムをビルドして、HEXを作ります。

## 用意するもの

- micro:bit v2 とデータ通信対応のUSBケーブル
- x64版Windows 11（Arm版Windowsは対象外）
- Docker Desktop（WSL 2バックエンド）、VS Code、MicrosoftのDev Containers拡張機能
- 初回のダウンロードに必要なネット接続と空き容量

## 1. Windows側に展開し、VS Codeで開く

新しいフォルダにZIPを展開します。下図の `haraken` はWindowsのユーザーフォルダ名の例です。エクスプローラーのアドレス欄に `%USERPROFILE%\dev` と入力すると、作成済みの `dev` フォルダを開けます。なければ自分のユーザーフォルダの中に作ります。

```text
C:\Users\haraken\dev\
└─ microbit-zephyr-led-pilot\  ← VS Codeで開くフォルダ
   ├─ .devcontainer\
   │  ├─ devcontainer.json
   │  └─ Dockerfile
   ├─ src\
   │  └─ main.c
   ├─ .gitignore
   ├─ CMakeLists.txt
   ├─ prj.conf
   ├─ LICENSE
   └─ README.md
```

同名フォルダが二重になったら、`README.md` と `.devcontainer` が直接入っている内側を開きます。展開直後に `build` やHEXはありません。

## 2. Dev Containerを開く

Docker Desktopを起動します。Windows側のVS Codeで教材フォルダを開き、Ctrl+Shift+Pから **Dev Containers: Reopen in Container** を実行します。

`.devcontainer/devcontainer.json` が使うDockerfileを指定し、`Dockerfile` がUbuntu、`west`、ARM用コンパイラなどを用意します。初回はツールのダウンロードが進行ログに表示されます。この段階ではZephyrのソースはまだ取得していません。

**次へ進める目印：** VS Code左下に「開発コンテナー」と表示されたら、新しいターミナルを開きます。`ls` で `CMakeLists.txt` が見え、`west --version` が `West version: v1.5.0` と出れば準備完了です。セットアップログのタブは残っていてもかまいません。

Windowsとコンテナでパスの見え方が違っても、教材フォルダは一つです。コンテナ側で作ったファイルは、Windows側の同じ教材フォルダにも現れます。WSLのターミナルやPowerShellを別に開く必要はありません。

## 3. ZephyrのソースとPythonの依存パッケージを取得する

コンテナ内のターミナルで、上から1行ずつ実行します。途中でエラーが出たら、次の行には進みません。

```bash
west init -m https://github.com/nrfconnect/sdk-nrf --mr v2.6.1 -o=--depth=1 .zephyr-workspace
cd .zephyr-workspace
west update --narrow -o=--depth=1
python -m pip install -r zephyr/scripts/requirements.txt
```

`west update` では複数のリポジトリを取得するため、初回は時間がかかります。`--narrow` は指定の版を直接取得するためのオプションです。`--depth=1` だけに置き換えないでください。取得中の通信エラーの場合は、`.zephyr-workspace` 内で同じ `west update` を再試行します。ZIPの展開や `west init` からやり直す必要はありません。

## 4. 自分でHEXを作り、書き込む

ターミナルが `.zephyr-workspace` にいる状態で実行します。新しいターミナルを開いた場合は、教材フォルダから `cd .zephyr-workspace` で入ってください。

```bash
west build -b bbc_microbit_v2 -d ../build ..
```

成功すると、Windows側の教材フォルダに `build\zephyr\zephyr.hex` ができます。USB接続したmicro:bitの **MICROBIT** ドライブへエクスプローラーでコピーします。micro:bit上の既存のプログラムは上書きされます。

**成功の目印：** 転送が終わり、基板の正面の5×5の中央が1点だけ光ります。背面のUSB付近のランプではありません。

## 5. 点を動かしてみる

`src/main.c` の5×5の表で、中央の `1` を `0` にして、そのすぐ上の `0` を `1` にします。同じコマンドでもう一度ビルドし、新しいHEXに書き換えると、光る点が1行上に移る想定です。

続けてnote記事の手順に沿うと、同じファイルを編集して、ハートの点灯と点滅を試せます。

## 動作を確認した環境

Windows 11（x64）、Docker Desktop（WSL 2バックエンド）、micro:bit v2。nRF Connect SDK v2.6.1（Zephyr v3.5.99-ncs1-1）、Zephyr SDK 0.17.4、west 1.5.0 を使います。

同じソースとDev Container設定の試用版で、新しいWindows側フォルダへの展開から取得・ビルドまでを確認し、自分で作ったHEXでLEDの点の移動、ハートの点灯、500 ms・250 msごとの点滅を実機で確認しました。

## ライセンス

このZIPに含まれる教材はMITライセンスです。詳細は `LICENSE` を参照してください。本教材が取得するZephyrやSDKなどはZIPには含まれず、それぞれのライセンスに従います。
