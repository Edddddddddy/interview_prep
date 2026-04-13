# GitHub PR 流程

PR 是 Pull Request，意思是“我在一个分支上改好了，请把这个分支合并到主分支”。它不是 Git 本身的概念，而是 GitHub/GitLab 这类代码平台提供的协作流程。

## 1 为什么要走 PR

直接 push 到 `main` 很快，但风险是没有 review、没有 CI 检查、回滚和讨论记录也不清晰。

PR 的价值：
- 改动在独立分支上，不直接污染主分支。
- 能看到完整 diff，方便 review。
- 能挂 CI，比如编译、测试、格式检查。
- 能在合并前讨论和修改。
- 合并后有清晰历史，方便追踪一次需求或修复。

## 2 本机 gh CLI 状态

本机已安装 GitHub CLI：

```powershell
"C:\Program Files\GitHub CLI\gh.exe" --version
```

如果新开一个 PowerShell 后 PATH 已刷新，可以直接用：

```powershell
gh --version
```

首次使用要登录：

```powershell
gh auth login
```

推荐选择：
- GitHub.com
- HTTPS
- Login with a web browser

登录后检查：

```powershell
gh auth status
```

## 3 标准 PR 流程

假设现在在仓库根目录：

```powershell
git status -sb
git pull --ff-only
git switch -c codex/add-some-notes
```

修改文件后先看差异：

```powershell
git diff
git status -sb
```

确认只包含本次改动后提交：

```powershell
git add <file1> <file2>
git commit -m "Add some notes"
```

推送分支：

```powershell
git push -u origin codex/add-some-notes
```

创建草稿 PR：

```powershell
gh pr create --draft --base main --head codex/add-some-notes --title "Add some notes" --body "补充面试复习笔记和案例说明。"
```

查看 PR：

```powershell
gh pr view --web
```

如果后续又修改了文件：

```powershell
git add <file>
git commit -m "Address review comments"
git push
```

同一个 PR 会自动更新。

## 4 合并 PR

本地检查没有问题、GitHub 上 CI/review 也通过后，可以在网页点 Merge，也可以命令行合并：

```powershell
gh pr merge --squash --delete-branch
```

常见合并方式：
- Merge commit：保留完整分支提交历史。
- Squash merge：把 PR 里的多个提交压成一个提交，主分支更干净。
- Rebase merge：把提交线性放到主分支后面，历史线性但要求更理解 git。

个人项目里推荐先用 squash merge，简单清爽。

## 5 本仓库建议流程

这个仓库是面试资料仓库，推荐：

```powershell
git switch main
git pull --ff-only
git switch -c codex/update-interview-notes
# 修改笔记或案例
git diff
git add interview_prep cpp_interview_cases linux_interview_cases qt_interview_cases
git commit -m "Update interview notes"
git push -u origin codex/update-interview-notes
gh pr create --draft --base main --head codex/update-interview-notes --title "Update interview notes" --body "补充面试复习笔记和可运行案例。"
```

如果只是你自己备份资料，也可以直接 push main；如果你想练习真实团队协作，就走 PR。

## 6 常见问题

`gh: command not found`：
- 重新打开 PowerShell。
- 或临时使用完整路径：`"C:\Program Files\GitHub CLI\gh.exe"`。

`You are not logged into any GitHub hosts`：
- 运行 `gh auth login`。

PR 里出现不相关文件：
- 不要 `git add -A`。
- 用 `git status -sb` 和 `git diff --staged` 检查。
- 只 `git add` 本次需要的文件。

推送被拒绝：
- 先 `git pull --ff-only`。
- 如果有冲突，解决冲突后再提交。

