# ARM64 litmus（GitHub arm64 runner）

## 目的
1. **CISB 验证**：clang -O2 在 aarch64 把 16B `volatile` struct 拆成两条 8B → 运行时撕裂？
2. **miscomp 搜索**：C11 atomics（MP/SB/spinlock/CAS）在真实弱内存 ARM 上是否被编译器破坏？

## 怎么跑
1. 建一个 **public** GitHub repo（arm64 hosted runner 对 public repo 免费）；
2. 把本目录（含 `.github/workflows/arm-litmus.yml`）推到 repo 根目录；
3. Actions 会自动跑 `gcc/clang × O0/O2`，或手动 `workflow_dispatch`；
4. 在 run 页面下载 `arm-litmus-*` artifacts、看日志。

## 预期
- `tearing`：clang O2 应 `tears>0`，clang O0 应 `tears=0`（若静态拆分在运行时成立）；
  gcc 可能相反（O0 撕裂、O2 单条 16B）。
- `atomics`：正常情况下 `mp_bad=0 sb_bad=0 spin=200000 cas=200000`；
  若非 0 → 可能是 **miscompilation**（可上报）。

## 注意
- `runs-on: ubuntu-24.04-arm` 适用于 **public repo**；private repo 可能需要付费/自托管 ARM runner。
- 若 `ubuntu-24.04-arm` 不可用，改成 `ubuntu-22.04-arm`。
