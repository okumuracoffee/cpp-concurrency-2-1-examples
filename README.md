# cpp_concurrency_2_1

『C++ Concurrency in Action, Second Edition』の **2.1 Basic thread management** に出てくるコード断片を、
**ローカルでビルド・実行できる最小構成**に落とし込んだサンプル集です。

## 動作要件
- CMake 3.16+
- C++17 対応コンパイラ
  - Linux/macOS: GCC / Clang
  - Windows: Visual Studio (MSVC)

## ビルド手順（推奨: out-of-source build）

```bash
cd cpp_concurrency_2_1
cmake -S . -B build
cmake --build build -j
```

## 実行例

```bash
./build/ex_2_1_0_simple_function
./build/ex_2_1_1_functor
./build/ex_2_1_1b_vexing_parse
./build/ex_2_1_1c_lambda
./build/ex_2_1_1d_oops_detach
./build/ex_2_1_2_join
./build/ex_2_1_3_try_catch_join
./build/ex_2_1_3b_thread_guard
./build/ex_2_1_4_detach_background
./build/ex_2_1_4b_edit_document
```

## 重要な用語メモ
- RAII（Resource Acquisition Is Initialization／リソース取得は初期化である）※
  - 「リソースの獲得をコンストラクタで行い、解放をデストラクタで行う」設計イディオム。
- UB（Undefined Behavior／未定義動作）※
  - 言語仕様が結果を規定しない動作。見えないバグになりやすい。

※ 本プロジェクトでは、原著の意図を壊さない範囲で、**危険な例（detach + 参照保持）**は
  “動くが危険” と “安全化した版” を同居させています。
