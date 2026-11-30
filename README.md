# Convert

An early version of a desktop application built with **Qt 6.7 / C++17**, with
an appearance based on the current Radit interface. The code is new; no code
has been copied from the Spotify-Downloader or Radit repositories.

## Implemented features

- Drag files and links directly into the list.
- Paste YouTube and Spotify URLs into the list with **Ctrl+V** or
  **right-click > Paste into list**.
- Convert with FFmpeg to MP4, MKV, WebM, MP3, WAV, FLAC, M4A, Opus and Ogg.
- **Audio…** configures new audio entries: bit rates from 64 to 320 kb/s,
  sample rate, and original, mono or stereo channels. WAV supports 16, 24 or
  32 bits; FLAC supports 16 or 24 bits. MP3 supports automatic sampling,
  32000, 44100 or 48000 Hz; Opus uses 48000 Hz.
- **Right-click > Audio options…** changes these settings for one entry or
  several entries with the same format. Hover over the Format cell to view
  the settings. Global settings persist between sessions; individual settings
  persist when queue restoration is enabled. They apply to local files and
  YouTube and Spotify downloads. Audio options are disabled for video outputs.
- YouTube links through yt-dlp, including playlist links.
- The YouTube log shows extraction and completed files, with unbuffered Python
  output. For audio output from a playlist, the original files for the entire
  entry are downloaded first, then converted to the selected format and saved
  to the destination. The log announces these stages to distinguish downloading
  from conversion.
- Spotify tracks, albums and public playlists through **external spotDL**.
- Each playlist occupies one entry. Pasting a link does not query or enumerate
  its songs; **Start queue** sends it directly to the download tool with the
  selected format and settings. There is no song counter, expansion into rows
  or three-minute playlist query limit. Spotify processes songs one at a time.
  When it confirms a completed song, Convert copies it to the output in the
  background as `Artist - Title.ext`, without an identifier. If that name
  exists, it adds ` (2)`, and so on. Songs already copied remain at the
  destination even if a later song fails. Each copy is verified by reading
  the destination and comparing its SHA-256 with the source; the local
  temporary file is then deleted. If copying or verification fails, the local
  original is retained. If deletion fails, the log reports it without copying
  the song again. If all songs are verified and saved, the entry is removed;
  otherwise it remains marked as failed and the partial local download is
  preserved. The log shows the paths. Wrapped log messages and accented names
  are handled when identifying completed songs. If a notification's name cannot
  identify a file unambiguously, downloading stops and downloaded files are
  retained; songs already saved remain at the destination.
- Rows are numbered from 1. The bottom bar shows current entries, pending,
  completed, failed and the session total (current plus completed). A playlist
  counts as one entry, rather than the number of songs it contains.
- Local files: output goes to each file's source folder.
- Links: output goes to the selected download folder.
- Individual formats: click a row's **Format** cell and choose from its
  dropdown. Spotify only offers audio formats. F2 is also supported.
- To change several entries, select them and click **Apply to selection**.
  This button also applies the global audio settings and the **URL output**
  folder to all selected entries, including local files.
- Sequential queue, progress, log, cancellation, retries and destination opening.
- **Clear log**, above the log or in its right-click menu, clears the displayed
  text. It can be used during downloads or conversions; new messages continue
  to appear, and the queue and files are unaffected.
- Tool preferences and optional queue restoration between sessions.
- Successfully completed jobs are automatically removed from the list. Their
  output remains on disk, and its location is recorded in the log.
- **Right-click > Clear list** empties the entire queue while it is stopped,
  preserving original files and outputs. The saved list is also cleared.

Editing controls are disabled during processing. **Stop queue** cancels the
current job and leaves subsequent jobs pending. Cancelled and failed entries
require **Retry selected** before starting the queue. Changing their format
also marks them as pending for another attempt.
By default, the application opens with an empty list. It retains paths, the
global format and preferences, but does not restore previous files or URLs.
To retain pending entries, enable **Preferences > Remember queue between
sessions**. When restoring a session, entries that were processing are marked
as cancelled; no download starts automatically.

Each dragged file is converted in its own source folder, even when files from
different folders are added together. This is the default destination, and
originals are preserved. To use **URL output** instead, select the files and
click **Apply to selection**. This change persists after closing and reopening
when queue restoration is enabled.
To choose a different location for a specific entry, use **right-click >
Change output folder…**. This also works with multiple selected rows. The
change marks entries as pending and persists between sessions when queue
restoration is enabled. This provides an alternative destination when a source
folder is not writable, without changing the default for other files.

For YouTube and Spotify, a new configuration defaults to the `salida/` folder
next to `convert.exe` (`out/bin/salida`). A previously saved folder is retained.
To change the destination of links already in the list, select them and click
**Apply to selection**; changing the top field alone only affects new URLs.
Quoted paths and local `file:///` URLs are accepted; relative paths are resolved
against the executable's location. The log shows the path used, and destination
write access is checked before starting the tools.

The list receives focus at startup so URLs can be pasted immediately. Multiple
URLs separated by spaces or line breaks are supported. Paste and drag controls
are disabled while the queue is processing. When queue restoration is enabled,
unfinished local files use their source folder unless another destination was
explicitly selected.
Completed jobs saved by older versions are skipped during restoration. Failed
and cancelled jobs remain until retried or manually removed. The completed
counter applies to the current session.

## Building on Windows

Selected kit: **official Qt 6.7.0 MinGW 64-bit**, with MinGW 11.2.0 from that
installation. Do not use MSYS2 tools or libraries with this kit.

### Opening with qmake in Qt Creator

1. Close any open CMake project using **File > Close Project**.
2. Choose **File > Open File or Project** and select **`convert.pro`**.
3. Select **Desktop Qt 6.7.0 MinGW 64-bit**. The kit must use the C++ compiler
   at `C:/Qt/Tools/mingw1120_64/bin/g++.exe`.
4. Enable a shadow build outside the source directory and use a build directory
   such as `out/creator-qmake-qt67-release`.
5. Click **Configure Project**, press **Ctrl+B** to build, then click **Run**.

`convert.pro` includes all sources, headers and resources. qmake generates moc
and rcc rules automatically. The executable is written to `out/bin`.
No C++ class changes are required to use qmake. A kit without an assigned C++
compiler must still be corrected before building with qmake.

### Building from PowerShell

From PowerShell in the project root:

```powershell
.\build.ps1 -Deploy
.\out\bin\convert.exe
```

The script runs qmake, builds in `out/qmake-qt67-mingw-release` and runs
`windeployqt` from the same kit. It does not install or download external tools.
Use `-QtRoot` and `-MinGWRoot` if your installation paths differ.
To build without copying Qt DLLs, run `./build.ps1`.
`CMakeLists.txt` remains available as an alternative; the primary workflow uses
`convert.pro` and does not depend on CMake or JOM.

On Windows, the build runs `prepare-runtime.ps1` to restore **medium integrity**,
the normal user level, on `convert.exe` and executables in `tools/` (as well as
the legacy `bin/` and `ffmpeg/` folders). This prevents a low integrity label
inherited from the build folder from starting Convert or its tools without
write access to ordinary music folders. It also sets that level on `out/bin`
and the tool folders so new executables inherit it when replaced by the linker.
The adjustment does not change folder access permissions or grant administrator
privileges. It can also be applied without rebuilding:

```powershell
.\prepare-runtime.ps1
```

Close and reopen Convert afterwards: a running process retains its previous
level. When adding this fix to a project already open in Qt Creator, run
**qmake** to refresh the post-build step. Reference:
[Windows mandatory integrity control](https://learn.microsoft.com/en-us/windows/win32/secauthz/mandatory-integrity-control).

## Runtime tools

For a source build, install tools separately from their official projects:

| Tool | Purpose | Automatic location next to the executable |
| --- | --- | --- |
| [FFmpeg](https://ffmpeg.org/download.html) | Conversion and post-processing | `tools/ffmpeg.exe` |
| ffprobe (same FFmpeg distribution) | Duration and conversion progress | `tools/ffprobe.exe` |
| [yt-dlp](https://github.com/yt-dlp/yt-dlp#installation) | YouTube downloads | `tools/yt-dlp.exe` |
| [spotDL](https://spotdl.readthedocs.io/en/latest/installation/) | Spotify links | `tools/spotdl.exe` |
| [Deno](https://github.com/denoland/deno/releases) | JavaScript runtime for YouTube | `tools/deno.exe` |

The first automatic search location is `tools/` next to `convert.exe`, which
in this workspace is `C:/Users/victo/Desktop/proyectos qt/convert/out/bin/tools/`.
The search then checks the legacy `bin/` and `ffmpeg/` folders, the executable's
folder and PATH. If a preference points to this executable's old `bin/` folder
and the file is no longer there, it is updated to `tools/` if the file exists
there. **Preferences** allows absolute paths, which take priority over automatic
search; leave a field empty to use automatic detection.
If spotDL is installed with Python, select `spotdl.exe` from that installation's
or virtual environment's Scripts folder. FFmpeg and ffprobe must be together
for yt-dlp post-processing. FFmpeg must include libx264, libvpx-vp9, libmp3lame,
AAC, FLAC, libopus and libvorbis encoders, depending on the selected format.
The application displays the tool's error if an encoder is missing.

For full YouTube support, recent yt-dlp versions use yt-dlp-ejs and a compatible
JavaScript runtime. Convert detects `deno.exe` in the same tool folders or through
**Preferences > deno**, and explicitly passes its path to both yt-dlp and spotDL.
It also adds that folder to its child processes' PATH. Use Deno 2.3 or later;
the local environment includes Deno 2.9.8 from the official Windows x64
distribution, with its license in `tools/deno-LICENSE.md`. When distributing
Convert, retain both the executable and its license in `tools`. Official yt-dlp
executables already include the corresponding EJS components. Reference:
[yt-dlp EJS guide](https://github.com/yt-dlp/yt-dlp/wiki/EJS).

Spotify integration follows the approach of the
[reference repository](https://github.com/WilliamSchack/Spotify-Downloader):
use Spotify links and metadata to locate audio on YouTube. This version delegates
that task to [spotDL](https://spotdl.readthedocs.io/en/latest/usage/).
It does not extract Spotify's audio stream. Matches depend on spotDL and may
refer to a different version of a song. OAuth, cookies and private playlist
access are not configured in this early version.

## Files and quality

Local conversions are written to a unique temporary file inside the destination,
without creating subfolders. This supports network folders that allow creating
files but restrict directory creation. Files are renamed only after successful
completion. The original name is retained with a different extension:
`name.ext`. If it already exists, `name (2).ext`, `name (3).ext`, etc. are used.
This also applies when source and output have the same format and folder.
Neither the input file nor an existing output is overwritten. Cancelling a
conversion removes its temporary file.

Downloads are saved **directly in the selected folder**, without creating
`descarga-…` subfolders. Final names contain no identifiers: Spotify uses
`Artist - Title.ext`, and YouTube uses the video title. Version details that
are part of a title are retained. If a name already exists, ` (2)`, ` (3)`, etc.
are added; previous outputs are not overwritten.

To verify downloads without confusing songs that share a title, files are first
downloaded to a local temporary working folder (`convert-download-XXXXXX`
under the tools' temporary directory). No working folders are created on the
output server. Identifiers appear only in these internal names. After validation,
files are copied to the destination in the background with clean names and
without overwriting existing files. Copying can be cancelled; if it fails, the
log shows the cause and the local download is retained. For Spotify, copying
begins with each completed-song notification, without waiting for the entire
playlist. If writing to the destination fails, spotDL is stopped and local
files are preserved for recovery.
Completed copies remain at the destination; the application attempts to remove
an incomplete copy. If downloading fails or is cancelled, partial files remain
in the working folder and the log shows its path. Retrying starts a new download.
Files and subfolders created by older versions are not renamed or moved.
YouTube progress reflects the tool's current stream, rather than an entire
playlist. Spotify and conversions without duration information show
indeterminate progress.

Verification uses final paths reported by yt-dlp and identifiers in the song
list generated by spotDL. Temporary spotDL reports are saved outside the output
folder, and errors are copied to the application log.
spotDL runs inside its working folder with a relative filename template to
prevent its path sanitization from changing the selected folder.

## Visual identity

The reference is the current local Radit application: `#181e2c` panels,
`#4e4d7a` violet headings, `#262c3b` controls, `#80A4AE` accents and Segoe UI.
The main window, preferences, menus, table and log follow this palette.
**Help > About Convert** opens a custom three-column dialog with a central logo,
version, author and tool credits in the Radit style.

The icon is an upright, thick, rounded **C**, following the lettering of the
reference screenshot, with the current blue-grey finish and diagonal bands.
It appears in the window, header, About dialog and Windows executable resources.
Its source is `svn/convert.svg`; `svn/convert.png` and `svn/convert.ico` are
included for use without additional SVG dependencies. The ICO contains sizes
from 16 to 256 pixels, and the PNG is 512 pixels.
Startup shows a splash screen based on Radit's composition: a dark background,
large C, white name, cyan lines, version and author. Its image is
`svn/splashscreen.png`, at double resolution (1000 × 572), displayed at
500 × 286 logical pixels with a brief reading interval that does not block
the event loop. The version is drawn at runtime.
To regenerate the icon, PNG and splash screen on Windows, run
`./generate-icon.ps1`; it uses System.Drawing and Arial Rounded MT Bold for the
splash name. The application uses the generated images and does not need that
font to display them. This script generates images; it does not build or run
the application.

After incorporating these files, run **qmake** in Qt Creator before building
to refresh the sources and executable icon.

Local MP4/MKV output uses H.264/AAC; WebM uses VP9/Opus. Audio encoding follows
the selected bit rate, sample rate, channel and bit depth settings described
above. yt-dlp selects available tracks, and output is converted or combined
according to the requested container. WAV/FLAC cannot restore quality lost
in a compressed source. Advanced encoder quality controls are not exposed.

The queue, paths and preferences are saved through QSettings in the user profile
(`RaditTools/Convert`); the log is kept in memory. On Windows, cancellation also
attempts to terminate child processes through a Job Object. If Windows prevents
grouping them, the log reports it. Forcibly closing the application may leave
temporary files behind.

Tools receive `TEMP`, `TMP` and `TMPDIR` pointing to a dedicated folder per job
inside `temp/` next to `convert.exe` (`out/bin/temp/run-XXXXXX`). This lets
PyInstaller-packaged yt-dlp and spotDL executables unpack without relying on
inherited temporary paths. If folders cannot be created there, Convert tries
its local data directory, then the system temporary directory. The path used
is logged and removed when the job finishes or is cancelled. Windows and
Qt Creator environment variables are not changed.

On Windows, spotDL also receives its own profile at `out/bin/data/spotdl-profile`
through its process environment. Its `.spotdl` folder is placed inside that
profile, and its dependencies' AppData paths are redirected there too. If the
executable's folder is not writable, Convert tries its local data directory.
This folder persists between jobs, and its location is logged.
Neither `C:/Users/<user>/.spotdl` nor Windows user profile permissions are changed.
Redirection is needed even with `--no-cache`, because spotDL creates its folder
while importing modules, before reading command-line options.

## Interface language

Convert uses **English** by default. In **Preferences → Language / Idioma**,
choose **English** or **Castellano** and click **Save / Guardar**. The choice is
saved in `interface/language` through QSettings and takes effect after closing
and reopening Convert. Cancelling Preferences discards the change.

The selection affects menus, the table, audio options, About, the splash screen,
the update manager and Convert's own log and installer messages. Messages from
FFmpeg, yt-dlp, spotDL, Windows and native dialogs retain the language supplied
by those tools or the system. Historical details saved in a queue also retain
their original text.

English translations are in `svn/english.json`, and Spanish source strings are
in the code's `i18n::text` calls. Both are embedded in the executable's resources;
no language files are needed alongside the application. `svn/qtbase_es.qm`,
from official Qt 6.7.0, is also included for standard Qt controls in Spanish
and distributed with Qt's notices and licenses. When adding new messages,
add their translations to the catalog and preserve placeholders such as
`%1` and `%2`.

## Updating Convert and its tools

**Help → Updates** shows installed and available versions and the status of
Convert, FFmpeg/ffprobe/ffplay, yt-dlp, spotDL and Deno. By default, it checks
at startup, at most once a day, and displays a notice in the bottom bar when
updates are available. Checks can also be run manually, and automatic checks
can be disabled. Downloading and installation start when you click **Update**
for the chosen component; updates cannot run while the queue is working.

The manager checks public Releases from `valgaba/convert`, `GyanD/codexffmpeg`,
`yt-dlp/yt-dlp`, `spotDL/spotify-downloader` and `denoland/deno`. It selects
stable Windows x64 packages; Convert previews can be enabled separately.
FFmpeg, ffprobe and ffplay are updated together. GitHub's published SHA-256
is required and checked before installation. If an installed version cannot
be read, or a compatible, verifiable release is unavailable, the dialog reports
the problem and does not replace that component.

New tools are installed in `tools/` and selected in Preferences. If an external
path was previously selected, its executable is preserved. Convert prepares
its package before closing, preserves the pending queue across the restart
and opens again afterwards. Updating Convert preserves installed tools,
preferences and audio/video output destinations. Write access to the
installation folder is required.

The installer saves replaced files in `.update-backup/<identifier>` and attempts
to restore them if replacement fails. Results are logged and, for Convert,
shown when the application reopens. Packages and diagnostics remain in the
`updates` folder in Convert's local cache; previous copies are retained for
manual recovery. Final file replacement cannot be cancelled, but downloading
and restart preparation can.

### Preparing a detectable release

The shared qmake and CMake version is read from `app-version.txt`. This name
avoids conflicting with the standard C++ `<version>` header on Windows.
For a new release:

1. Change `app-version.txt` to a higher number in `major.minor.patch` format.
2. Build and deploy with `./build.ps1 -Deploy`, then validate the application.
3. Prepare `out/bin/licenses/` with licenses and notices for Qt, its dependencies
   and the bundled tools. A different folder can be supplied through
   `-LicenseDirectory`.
4. Run `./package-release.ps1`. It creates a unique folder in `out/releases`
   containing `convert-<version>-windows-x64.zip` and `SHA256SUMS.txt`, excluding
   personal data, queue contents, temporary files and previous update backups.
5. Publish both files as assets of the repository's `v<version>` Release.
   A prerelease is only offered when that channel is enabled.

The packaging script does not build or publish. Replacing an existing download
without increasing its version does not offer an update: the comparator
requires a higher version. Distributions predating this manager need an initial
manual update to incorporate it. Adding the manager does not generate or
publish a Release automatically.

## Validation still required

The published Windows package has been built and deployed, and its archive
contents have been verified with SHA-256. Functional and portability checks
remain necessary:

1. Build with `./build.ps1 -Deploy` and open `out/bin/convert.exe`.
2. Configure tools; convert audio and video files with spaces and accented
   characters in their names. Check format, playback and original preservation.
3. Repeat a conversion to the same destination and check that another name
   is used.
4. Try a YouTube link you own and a public Spotify link. Check outputs and
   the log, including a playlist with an unavailable item.
5. Cancel a conversion and a download. Confirm that activity stops, subsequent
   jobs remain pending and retry works.
6. Close and reopen: the list should be empty by default while format, paths
   and window geometry are preserved. Enable Remember queue between sessions
   and check that pending, cancelled and failed entries are restored only then.
7. Try a missing tool, missing file and unwritable destination. Errors should
   be reported while allowing the rest of the queue to continue.
8. Drag files from two different folders and check that each retains its source
   folder when its format is changed in its own cell. Then click **Apply to
   selection**: selected rows should adopt both the top format and **URL output**
   folder. With queue restoration enabled, check persistence after restarting.
9. Paste URLs with Ctrl+V and the context menu, into both empty and populated
   lists. Their destinations should be the selected download folder.
10. Choose different formats in two rows and check that only the edited row
    changes. Spotify must not offer video formats.
11. Complete the first job in a queue: it should disappear and the next should
    start without skipping entries. Failed and cancelled entries should remain.
12. Download two songs or videos with the same name. Output names should have
    no identifiers, using numeric suffixes to preserve all files.
13. Open **Help → Updates** and check versions and offline messages. Use a copy
    of the installation to validate a tool update, download cancellation and
    a Convert restart with a pending queue. Check the backup and recovery from
    an incomplete package or unwritable destination before relying on the manager.
14. With no saved language preference, check startup in English. In Preferences,
    select Castellano, save and reopen: review menus, the table, audio, About,
    log and updates. Switch back to English and repeat. Cancelling a language
    change should retain the previous choice; paths and formats should persist
    in both languages.

The project targets Windows. Linux has not been validated; process tree
cancellation is implemented specifically for Windows.

## Structure and distribution

`svn/` contains sources and resources; `lib/` documents dependencies; `out/`
contains build output and executables. This organization follows the Radit
project layout. Third-party executable binaries are not committed to the
source repository; downloadable Windows packages include the tools, Qt DLLs,
plugins and license notices. When distributing, retain the DLLs and plugins
generated by windeployqt and review the licenses of Qt, FFmpeg and every
bundled tool. Downloadable packages are published as GitHub Release assets.
