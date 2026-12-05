# 共享记账 - Lab3提交源码

本目录保留应用源码、测试源码、界面资源、CMake配置和必要的构建脚本。GitHub仓库提供源码和UML；课程提交的完整ZIP另附Windows运行包和验收运行说明。

## 直接运行课程提交包

适用于Windows 10/11 x64。完整解压实验ZIP后，在Windows文件资源管理器中打开code文件夹，双击“双击启动共享记账.cmd”。在VS Code中双击只会打开脚本内容，不会执行。

该入口使用同目录app中的已编译客户端、记账服务和运行依赖，不需要安装Qt或Visual Studio，也不需要联网下载依赖。必须完整保留app，不要只复制一个exe。GitHub源码目录不包含这份现成运行包；仅下载源码时，请使用下面的编译方式。

## 从源码编译和运行

环境：Windows x64、Visual Studio 2022“使用C++的桌面开发”（含MSVC x64、Windows SDK、CMake和Ninja）、Qt 6.8.3 MSVC x64。详细步骤见课程提交包内的“验收运行说明.txt”。

外层提交文件夹仍按“实验3_学号_中文姓名”命名。自行编译时，把整个code复制到英文路径C:\Lab3\code，避免本机CMake在特定中文路径下配置异常；不要只复制src。

在Windows PowerShell中逐条执行：

```powershell
Set-Location -LiteralPath "C:\Lab3\code"
$env:QT_ROOT = "C:\Lab3\code\.tools\qt\6.8.3\msvc2022_64"
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\Setup.ps1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\Build.ps1 -Fresh
$LASTEXITCODE
Get-Item .\build\msvc-release\shared_ledger.exe, .\build\msvc-release\ledger_service.exe | Select-Object Name, Length, LastWriteTime
.\run.cmd
```

首次准备Qt需要联网，看到“Environment is ready”后再执行构建。构建命令完全结束后，立即检查$LASTEXITCODE应为0，后台测试汇总应显示“100% tests passed, 0 tests failed out of 12”，并确认生成了两个exe。若命令报错或返回非0，应先排查，不继续启动。仅出现“Configuring done”或“Generating done”不能作为编译成功的依据。

run.cmd启动build\msvc-release中的新程序；专用双击入口启动app中的现成程序。重新编译不会自动覆盖app。切换验收方式前，请关闭全部共享记账窗口，等待约6秒，再运行另一个入口，避免复用尚未退出的本机服务。当前运行包与源码实现的功能一致；若以后修改源码，需要另行更新app才能使直接运行包同步变化。

没有默认账号。从“注册”创建自己的账号；创建账本者为管理员，可按用户名邀请其他已注册用户，在邀请时指定账本角色，对方接受后加入。普通成员可参与录入，只读成员用于查看。记账时选择实际付款人和费用承担人，再提交、审核和结算。

版本0.9.4新增账号安全。新注册后请保存仅当次展示的恢复码。旧账号登录后在右上角“账号安全”验证当前密码生成恢复码，也可修改密码；登录页“忘记密码”通过此前保存的恢复码重置。修改或重置后全部旧会话失效，账本和账目保留。旧恢复码重新生成/使用后失效；未设恢复码且忘记密码，或密码和恢复码同时遗失时，不能自助恢复。账本管理员不能代改其他账号密码。

当前需求及本轮变更说明位于docs/requirements.md和docs/account-security-change.md。

## 文件用途

- src/：手写C++应用代码。
- tests/：自动测试源码，CMake默认构建和测试需要，故保留。
- resources/：界面样式，运行时由Qt资源系统加载。
- scripts/：环境、编译、运行、风格、代码量和桌面验证工具。
- licenses/：第三方组件许可文本。
- CMakeLists.txt / CMakePresets.json / .clang-format：构建和风格配置。
- app/、双击启动共享记账.cmd、验收运行说明.txt：课程提交ZIP附带的直接运行程序、启动入口和详细验收说明。

检查代码量：scripts/Measure-Code.ps1。
检查格式：scripts/Format.ps1。
原生桌面验证：scripts/Verify-Desktop.ps1 -IdentityFlows、-SecurityFlows或-RecoveryFlows，每次选一套；测试使用独立临时数据。

UML图及PlantUML源文件位于外层UML目录。实验报告PDF位于与code、UML并列的位置。
提交目录不附带本机运行数据库、已下载的Qt开发SDK或旧构建缓存；首次自行编译时由Setup.ps1准备Qt，并由Build.ps1重新生成构建目录。现成运行包适用于Windows x64，当前包不包含macOS或Linux原生运行程序。
