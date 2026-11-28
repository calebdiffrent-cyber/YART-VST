# Build YART in the cloud (no local compiler installation)

This project includes a GitHub Actions workflow that builds the Windows VST3 in a hosted
Windows runner. You do not need to install Visual Studio, CMake, or JUCE on your PC.

## One-time setup
1. Sign in to GitHub and create a new **private** repository named `YART`.
2. Upload the contents of this project folder to that repository (the `.github` folder must be included).
3. Open the repository's **Actions** tab.
4. Select **Build YART VST3 (Windows)** in the left sidebar.
5. Click **Run workflow**, then the green **Run workflow** button.
6. Wait for the run to finish successfully.
7. Open the completed run and download the `YART-Windows-VST3` artifact.

## Install in FL Studio
1. Extract `YART-Windows-VST3.zip`.
2. Copy `YART.vst3` to:
   `C:\Program Files\Common Files\VST3\`
3. In FL Studio, open **Options > Manage plugins** and click **Find plugins**.

This workflow produces a Windows VST3 build. GitHub Actions artifacts are retained for 14 days.
A successful build still needs testing in the target DAW before being treated as a production release.
