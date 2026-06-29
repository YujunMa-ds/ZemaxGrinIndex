# AGENTS — 开发环境与编译说明

## 环境要求

| 项目 | 要求 |
|------|------|
| 操作系统 | Windows (x64) |
| 编译器 | Microsoft Visual Studio 2022 (或更高版本) |
| 目标平台 | x64 (64 位) |
| Zemax | OpticStudio (64 位版本) |

## Visual Studio 安装

建议安装 **Visual Studio 2022 Community**（免费），下载地址：

https://visualstudio.microsoft.com/vs/community/

安装时勾选 **"使用 C++ 的桌面开发"**（Desktop development with C++）工作负载，确保包含 MSVC v143 生成工具和 Windows SDK。

## 编译步骤

打开 **开发者命令提示符**（x64 原生工具）：

方式一：在开始菜单搜索 "Developer Command Prompt for VS 2022"
方式二：在 PowerShell 中加载环境：

```powershell
Import-Module "D:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools\Microsoft.VisualStudio.DevShell.dll"
Enter-VsDevShell -VsInstallPath "D:\Program Files\Microsoft Visual Studio\2022\Community" -DevCmdArguments '-arch=x64 -no_logo'
```

然后编译：

```bat
cl /LD /MT /O2 /Fe"Mygrin.dll" Mygrin.c /link /NOLOGO
```

### 编译参数说明

| 参数 | 说明 |
|------|------|
| `/LD` | 生成 DLL |
| `/MT` | 静态链接运行时（无需安装 VC++ 运行库） |
| `/O2` | 速度优化 |
| `/Fe"Mygrin.dll"` | 指定输出文件名 |
| `/link /NOLOGO` | 链接时取消版权信息 |

## 验证 DLL

编译成功后，用 dumpbin 验证导出函数：

```bat
dumpbin /EXPORTS Mygrin.dll
```

预期输出包含 `UserGrinDefinition`、`UserParamNames`、`UserParamScale` 三个函数。

## 注意

1. **必须使用 C 语言编译**：文件后缀 `.c` 确保编译器按 C 规则处理（不会产生名称修饰）
2. **必须编译为 64 位**：Zemax 仅支持 64 位 DLL
3. **`/MT` 推荐**：静态链接避免目标电脑缺少 VC++ 运行库
4. 如果 Visual Studio 安装路径不同，调整上述 `-VsInstallPath` 参数
