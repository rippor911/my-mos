#!/bin/bash

LOG_DIR="logs"
REPORT_DIR="reports"

# 如果缺少参数
if [ $# -eq 0 ]; then
    echo "analyze.sh: No date provided" # 打印消息，立即退出
else
	# 获取日期参数
	DATE=$1

	# 构建文件路径
	error_src=./$LOG_DIR/$DATE/error.log
	access_src=./$LOG_DIR/$DATE/access.log
	error_dst=./$REPORT_DIR/$DATE/error.log
	access_dst=./$REPORT_DIR/$DATE/access.log
	summary_dst=./$REPORT_DIR/$DATE/summary.txt

	mkdir -p ./$REPORT_DIR
	chmod 775 ./$REPORT_DIR
	mkdir -p ./$REPORT_DIR/$DATE
	chmod 775 ./$REPORT_DIR/$DATE

	# 查找包含 ERROR 的行
	errors=$(grep "ERROR" "$error_src")
	echo "$errors"
	if [ -n "$error" ]; then
    		# 仅当结果非空时保存
		touch $error_dst
		chmod 664 $error_dst
		echo $errors > $error_dst
		echo you are right
	fi
	# 思考如何处理特殊字符
	sed 's/\/127\.0\.0\.1/\/localhost/g' "$access_src" > "$access_dst"
	chmod 664 $access_dst

	# 思考综合使用提示命令
	awk TODO "$access_src" | TODO | TODO | TODO | TODO
fi
