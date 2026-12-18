# fcitx5-autochinese

如果你在 Rime 里按 Shift 临时切到英文，切出输入法后再切回来，Rime 可能仍然处于英文模式。这个插件会在切回 Rime 时自动恢复中文。

插件监听 Fcitx 5 的 `InputContextSwitchInputMethod` 事件。只有从其他输入法切入 Rime 时，才通过会话 D-Bus 异步调用 `org.fcitx.Fcitx.Rime1.SetAsciiMode(false)`。它不轮询，也不修改 Rime 的按键配置。

## 依赖

适用于 Linux 上的 Fcitx 5 和 fcitx5-rime。需要启用 Fcitx 的 D-Bus 组件，并在输入法列表里添加 Rime（中州韵）。已在 Ubuntu 24.04、Fcitx 5.1.7 和 fcitx5-rime 5.1.4 上验证。

Ubuntu 24.04 可用以下命令安装运行和编译依赖。

```bash
sudo apt install fcitx5 fcitx5-rime libfcitx5core-dev build-essential cmake pkg-config
```

## 编译和安装

从仓库根目录运行以下命令。默认安装到当前用户的 `~/.local`，无需重新编译 Fcitx 或 Rime。

```bash
cmake -S plugins/fcitx5-autochinese -B build/autochinese \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build/autochinese
cmake --install build/autochinese
```

先提交正在输入的文字，再重启 Fcitx 5。

```bash
fcitx5 -rd
```

注册文件内含动态库的绝对路径。若要改变安装位置，请在配置阶段修改 `CMAKE_INSTALL_PREFIX` 并重新构建。仅在安装阶段传入 `--prefix` 会使路径不匹配。

## 验证

1. 在文本框中切换到 Rime，按 Shift 进入英文模式，确认能直接输入英文。
2. 用 Fcitx 的切换快捷键切到键盘布局，再切回 Rime。
3. 输入拼音，应直接出现中文候选词。再次按 Shift 仍可切换英文。

如果没有生效，请在 Fcitx 附加组件中查找「切入中州韵时自动恢复中文」，并确认当前输入法的内部名称为 `rime`。

```bash
fcitx5-remote -n
```

## 卸载

按上述路径安装时，删除注册文件和动态库，再重启 Fcitx 5 即可。

```bash
rm "$HOME/.local/share/fcitx5/addon/autochinese.conf"
rm "$HOME/.local/lib/fcitx5/autochinese/libautochinese.so"
fcitx5 -rd
```
