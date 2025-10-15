#!/bin/bash

# 检查当前分支是否为1015
current_branch=$(git symbolic-ref --short HEAD)
if [ "$current_branch" != "1015" ]; then
  echo "当前不在1015分支，正在切换到1015分支"
  git checkout 1015
fi

# 逐行读取提交哈希并cherry-pick
while read commit; do
  echo "正在cherry-pick提交: $commit"
  git cherry-pick $commit

  # 检查cherry-pick是否成功
  if [ $? -ne 0 ]; then
    echo "cherry-pick 失败，提交: $commit"
    echo "请解决冲突后，执行 git cherry-pick --continue，然后按回车继续，或按Ctrl+C退出脚本"
    read -p "解决冲突后按回车继续..."
  fi
done < commits_to_pick.txt

echo "所有提交cherry-pick完成！"
