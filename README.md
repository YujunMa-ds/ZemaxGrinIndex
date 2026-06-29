# MyGRIN — Zemax GRIN DLL

椭球渐变折射率（GRIN）自定义 DLL，用于 Zemax OpticStudio 非序列模式。

## 折射率公式

椭球方程为 `(x/a)² + (y/b)² + (z/c)² = 1`。

归一化距离平方：
```
rn² = (x/a)² + (y/b)² + (z/c)²
```

折射率分布（抛物线形渐变）：
```
n(rn) = 1 + (n0 - 1) * (1 - rn²)   for rn <= 1
n(rn) = 1                             for rn > 1
```

| 位置 | 折射率 |
|------|--------|
| 椭球中心 (rn=0) | n0 |
| 椭球边界 (rn=1) | 1 |
| 椭球外部 (rn>1) | 1 |

外表面折射率为 1，可无缝嵌入空气或其他均匀介质中。

## Zemax 参数

| 参数 | 字段 | 说明 |
|------|------|------|
| Parameter 1 | n0 | 中心折射率（≤ 1） |
| Parameter 2 | a | x 方向半轴长（透镜单位） |
| Parameter 3 | b | y 方向半轴长（透镜单位） |
| Parameter 4 | c | z 方向半轴长（透镜单位） |

## 在 Zemax 中使用

1. 将 `Mygrin.dll` 复制到 `{Zemax}\DLL\GRIN\` 目录
2. 非序列模式下插入一个物体（如球体、椭球体）
3. 在物体属性的 **Index Profile** 中选择 **Gradient Index**
4. 选择 DLL 为 `Mygrin.dll`
5. 设置参数 n0, a, b, c

> **注意**：当 a = b = c 时退化为球体。

## DLL 导出函数

| 函数 | 用途 |
|------|------|
| `UserGrinDefinition` | 计算折射率 n 及 n·dn/dx, n·dn/dy, n·dn/dz |
| `UserParamNames` | 返回参数名称 |
| `UserParamScale` | 支持 Zemax 缩放工具 |

## 文件结构

```
Mygrin.c     — C 源代码
Mygrin.dll   — 编译好的 64 位 DLL
README.md    — 使用说明
AGENTS.md    — 编译环境与开发说明
```
