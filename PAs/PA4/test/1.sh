#!/bin/bash

# 设置路径
INPUT_DIR="given/in"
OUTPUT_DIR="given/out"
ACTUAL_DIR="given/actual"  # 用于存放实际输出

# 创建实际输出目录
mkdir -p "$ACTUAL_DIR"

CORRECT=0
WRONG=0

# 遍历所有输入文件
for input_file in "$INPUT_DIR"/*.txt; do
    # 获取文件名（不含路径）
    filename=$(basename "$input_file")
    
    # 生成对应的输出文件名
    expected_output="$OUTPUT_DIR/$filename"
    actual_output="$ACTUAL_DIR/$filename"
    
    echo "测试: $filename"
    
    # 运行程序并将输出保存到实际输出文件
    # 替换your_program为你的程序名
    ../code/pa4 < "$input_file" > "$actual_output"
    
    # 比较实际输出和预期输出
    if diff -q "$expected_output" "$actual_output" > /dev/null; then
        echo "✅ 通过: $filename"
	CORRECT=$((CORRECT+1))
    else
        echo "❌ 失败: $filename"
        echo "差异:"
        diff "$expected_output" "$actual_output"
        echo "---"
	echo "预期:"
	cat "$expected_output"
	echo "实际:"
	cat "$actual_output"
	WRONG=$((WRONG+1))
    fi
done
echo "正确数: $CORRECT"
echo "错误数: $WRONG"