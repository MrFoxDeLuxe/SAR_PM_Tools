**English** | [Русский](README.ru.md)

# SAR Private Match Tools (`SAR_PM_Tools`)

A desktop utility built with C++ and Qt 5 to automate chat commands and streamline lobby management for **Super Animal Royale** private matches.

<img width="747" height="662" alt="image" src="https://github.com/user-attachments/assets/21f48e2a-14f9-4831-834a-e19e7c07026a" />

---

## Features

* **Match Rules & Modifiers:** Quickly toggle bots, emus, hamster balls, weapons, throwables, armor, delivery moles, pets, night mode, gas behavior, one-hits mode, god mode, and jump rolls.
* **Custom Match Parameters:** Adjust sliders for gas speed, gas damage, bullet speed, and overall damage multipliers.
* **Spawn Weights Editor:** Fine-tune spawn rates (`0` to `5`) for individual standard and featured weapons, grenades, bananas, and utility items, or set all weights at once (`0`, `1`, `5`).
* **Item & Weapon Spawner:** Select specific weapons (with automatic ammo) and items to spawn in-game, including an **Infinite Spawn** loop (hold `Backspace` to stop).
* **Preset System:** Save, load, update, and delete custom match configurations locally in the `presets/` folder.
* **Pre-Match Announcements:** Automatically send a custom `/yell` message to players right after starting the match.
* **Always on Top (Optional):** Includes a toggleable option to pin the utility window above the game when needed.

---

## How to Use

1. Download the latest release archive (`sar-pm-tools-windows-x64-release.zip`) from the [Releases](../../releases) page and extract it to any folder.
2. Launch **Super Animal Royale** and create a private match lobby.
3. Run `SAR_PM_Tools.exe` and configure your desired match settings, item weights, or items to spawn.
4. Click **Start** (or **Spawn chosen items**).
5. **Switch focus back to the Super Animal Royale window within 3 seconds** — the tool will automatically open the in-game chat and paste the configured commands.

> **Tip:** You can test the output safely by switching to an empty **Notepad** window within the 3-second countdown.

---

## Building from Source

### Prerequisites
* **OS:** Windows (x64)
* **IDE & Compiler:** Visual Studio 2022 (or newer) with the **Desktop development with C++** workload (MSVC, CMake 3.21+, Ninja)
* **Dependencies:** Qt 5 (`Core`, `Gui`, `Widgets`, `Concurrent`) discoverable by CMake (e.g., via `CMAKE_PREFIX_PATH` or `vcpkg`)

### Build & Packaging Steps

1. **Clone the repository** into any local folder:
   ```bash
   git clone https://github.com/MrFoxDeLuxe/SAR_PM_Tools
   ```
2. **Open the project as a folder in Visual Studio** (`File → Open → Folder...` and select the cloned `SAR_PM_Tools` directory). Wait a few seconds for CMake configuration to finish.
3. **Configure `x64-Release` as a `Release` build:**
   * Select **`x64-Release`** in the top toolbar dropdown (if it does not exist yet, click *Manage Configurations...* and add it).
   * Open *Manage Configurations...* (`CMakeSettings.json`), select **`x64-Release`**, and make sure **Configuration type** is set to **`Release`** instead of the default `RelWithDebInfo` (otherwise packaging and text encoding plugins may not work properly). Save the file (`Ctrl + S`).
4. **Select the startup item:** in the top toolbar dropdown next to the green **Run** button (*Select Startup Item...*), choose **`SAR_PM_Tools.exe`** if you want to run or debug the app directly from Visual Studio.
5. **Build the executable** by pressing **`Ctrl + Shift + B`** (or via `Build → Build All`).
6. **Package the standalone release archive** by opening a terminal in the project root folder (e.g., Developer PowerShell in Visual Studio) and running:
   ```powershell
   cmake --build out/build/x64-Release --target package_release
   ```
   This will bundle `SAR_PM_Tools.exe`, all required Qt 5 / MSVC runtime DLLs, plugins, and license files into `out/build/x64-Release/sar-pm-tools-windows-x64-release.zip`.

### Modifying the UI

If you want to customize the application layout or widgets:
1. Open `src/PMToolsUI.ui` using **Qt Designer** and apply your changes.
2. Open a terminal inside the `src` directory and regenerate the UI header file before rebuilding the project:
   ```bash
   uic PMToolsUI.ui -o PMToolsUI.h
   ```

---

## License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

### Third-Party Libraries
* **[Qt 5](https://qt.io)** (`QtCore`, `QtGui`, `QtWidgets`, `QtConcurrent`) — licensed under the [GNU Lesser General Public License v3.0 (LGPLv3)](LICENSE.LGPLv3).
