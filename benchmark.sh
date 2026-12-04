#!/bin/bash
set -euo pipefail

# --- 設定 ---
OUT_FILE="result.csv"        # 結果を追記するファイル
RUN_COUNT=10                 # 実行回数

# 事前コンパイルなどが必要であればここに記載
g++ -O3 -std=c++23 test.cpp -o benchmark

# 実時間のみに設定
TIMEFORMAT="%R"

echo "Running ${RUN_COUNT} times..."
for i in $(seq 1 "${RUN_COUNT}"); do
    timestamp=$(date "+%Y-%m-%d %H:%M:%S")
    
    # 実行コマンドはここで調整
    elapsed=$( { time "./benchmark" > /dev/null; } 2>&1 )
    
    echo "${timestamp},${i}回目,${elapsed}" >> "${OUT_FILE}"
    echo "Run ${i}: ${elapsed} sec"
done

echo "Done. Results appended to ${OUT_FILE}"