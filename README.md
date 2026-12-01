# Job Application

<img src="logo.png" width="150" alt="Job Application logo" align="right">

A joke mod for Geometry Dash, made with [Geode](https://geode-sdk.org).

Tired of jumping over spikes **for free**? **CUBE CORP** is hiring! Press the **briefcase** button in the main menu and fill out a 100% serious job application form.

## Features

- A real-looking paper job application form, filled in with blue ink
- Your own cube as the passport photo
- Personal info, education, expected salary (in orbs), interview questions and a sworn statement
- Human Resources leaves red pen comments as you fill it in
- Sign it yourself, if you can catch the submit button
- An official response letter with a big rubber stamp (spoiler: you're not getting hired)
- Achievements for collecting rejections

## Installation

1. Install [Geode](https://geode-sdk.org/install) for Geometry Dash.
2. Download `angelus11.job-application.geode` from the [latest release](https://github.com/ANGELUSD11/GDJobApplication/releases/latest).
3. Copy it into the `geode/mods` folder inside your Geometry Dash installation folder.
4. Restart the game and look for the briefcase button in the bottom row of the main menu.

## Compatibility

| Platform | Geometry Dash | Geode |
|----------|---------------|-------|
| Windows  | 2.2091        | 6.1.0 |

## Building from source

Follow the official Geode setup guide: [Geode CLI](https://docs.geode-sdk.org/getting-started/geode-cli), [SDK](https://docs.geode-sdk.org/getting-started/sdk) and [IDE setup](https://docs.geode-sdk.org/getting-started/ide-setup). On Windows you need Clang (LLVM), Ninja and the Visual Studio Build Tools with the C++ workload.

Then run, from the project folder:

```
geode build --ninja
```

The packaged mod is written to `build/angelus11.job-application.geode`, and it is installed automatically if you have a Geode CLI profile set up.
