# Qt-examples

Small, self-contained Qt 6 Widgets examples. Each folder is its own CMake project that shows one technique, from custom widgets and layouts to threading, IPC, testing and debugging on Windows.

## Requirements

- Qt 6.5 or above
- CMake 3.25 or above
- A C++23 compiler
- Code style: [Google](https://google.github.io/styleguide/cppguide.html), applied with the root [`.clang-format`](.clang-format)

Some examples need extra Qt modules or third-party libraries. They are listed in the tables below.

## Build

Every example builds on its own. Build any example the same way:

```sh
cmake -S LineChart -B LineChart/build -DCMAKE_PREFIX_PATH=<path-to-Qt6>
cmake --build LineChart/build
```

Binaries are written to `<build>/Debug` or `<build>/Release`.

## Examples

### Widgets and UI

| Example | What it shows |
| --- | --- |
| [ButtonToggle](ButtonToggle) | A checkable `QPushButton` whose `toggled` signal fires when another button calls `setChecked()` on it |
| [CircularSlider](CircularSlider) | A `QSlider` with a round handle, made with a style sheet only |
| [Dialog](Dialog) | Showing a modal `QDialog` with `exec()`, `open()` or `show()`, and reading its result |
| [FlowLayout](FlowLayout) | A layout that wraps child widgets onto new lines, like text |
| [HoverDialog](HoverDialog) | A frameless, translucent dialog pinned to the bottom of its parent that expands and collapses |
| [LineChart](LineChart) | A line chart with `QChart`, `QLineSeries` and `QChartView` (Qt Charts) |
| [Magnifier](Magnifier) | A magnifying glass over a `QGraphicsView`, with ×1, ×2 and ×4 zoom driven by a state machine (Qt State Machine) |
| [NavigateWidget](NavigateWidget) | A custom-painted step-by-step panel with word-wrapped text and Prev/Next buttons, drawn with `QPainter` and hit-tested by hand for hover and press states |
| [StyledComboBox](StyledComboBox) | A large, touch-friendly `QComboBox` with a custom list view and kinetic scrolling (`QScroller`) |
| [TextDocument](TextDocument) | Building a formatted report with `QTextDocument` and printing it to PDF (Qt Print Support) |
| [TwoWindows](TwoWindows) | Showing two full-screen windows, one per monitor, and reacting when a screen is added or removed |

### Graphics View

| Example | What it shows |
| --- | --- |
| [GraphicsViewLayout](GraphicsViewLayout) | Laying out widgets inside a `QGraphicsScene` with `QGraphicsGridLayout` and fitting the view to the content |

### Input and events

| Example | What it shows |
| --- | --- |
| [EventLoop](EventLoop) | Running a local `QEventLoop` and leaving it with a signal |
| [ImageGestures](ImageGestures) | Pinch, pan and swipe gestures on an image (ported from the Qt example) |
| [PreventAltAndF4](PreventAltAndF4) | An application-wide event filter that blocks closing the window with Alt+F4 |
| [TouchEvent](TouchEvent) | Handling `QTouchEvent` and turning touches into mouse events |

### Core and object model

| Example | What it shows |
| --- | --- |
| [AvoidRawPointer](AvoidRawPointer) | Polymorphism with `std::unique_ptr` instead of raw owning pointers |
| [QProperty](QProperty) | Declaring a `Q_PROPERTY` with a `NOTIFY` signal and setting it through `setProperty()` |
| [StateMachine](StateMachine) | `QStateMachine` with nested states and several shallow and deep `QHistoryState`s, plus a live diagram of the active states (Qt State Machine) |

### Threading

| Example | What it shows |
| --- | --- |
| [CPUStressTest](CPUStressTest) | Loading every CPU core with `std::thread` workers that can be started and stopped |
| [Thread](Thread) | The worker-object pattern: `QObject::moveToThread()` with signals and slots |
| [ThreadPool](ThreadPool) | Running `QRunnable` tasks on `QThreadPool` |

### Processes and IPC

| Example | What it shows |
| --- | --- |
| [ExternalCall](ExternalCall) | Starting and stopping another program with `QProcess` |
| [LocalIPC](LocalIPC) | A client and a server talking over `QLocalServer` / `QLocalSocket` with `QDataStream` |
| [RestartApplication](RestartApplication) | Restarting the running application with `QProcess::startDetached()` |
| [SerialPort](SerialPort) | Serial communication on a worker thread (Qt Serial Port) |

### Data and serialization

| Example | What it shows |
| --- | --- |
| [BinarySerialization](BinarySerialization) | Comparing the file size of a `QImage` saved with `QDataStream`, as JSON, and as CBOR |
| [Database](Database) | SQLite with `QSqlDatabase`, `QSqlQuery` and `QSqlTableModel` (Qt SQL) |
| [JsonlGenertor](JsonlGenertor) | Appending text entries with a UUID to a JSON Lines (`.jsonl`) file |
| [QImageToQJsonValue](QImageToQJsonValue) | Converting a `QImage` to a Base64 `QJsonValue` and back |
| [WriteFileSafely](WriteFileSafely) | Saving a file with `QSaveFile`, so a failed write leaves the existing file unchanged |

### Testing

| Example | What it shows |
| --- | --- |
| [GoogleTest](GoogleTest) | Unit tests with GoogleTest, fetched by CMake `FetchContent` (no Qt needed) |
| [UnitTest](UnitTest) | Unit tests with Qt Test (`QTEST_MAIN`) |

### Logging, debugging and diagnostics (Windows)

| Example | What it shows |
| --- | --- |
| [Log4Qt](Log4Qt) | Logging to the console and to a file with Log4Qt, including redirected Qt messages |
| [MemoryLeakDetectCRT](MemoryLeakDetectCRT) | Finding memory leaks with the MSVC debug CRT (`_CrtSetDbgFlag`) |
| [MemoryLeakDetectVLD](MemoryLeakDetectVLD) | Finding memory leaks with Visual Leak Detector |
| [MiniDump](MiniDump) | Writing a `.dmp` crash dump with `MiniDumpWriteDump` when the program crashes |

### Project setup

| Example | What it shows |
| --- | --- |
| [Doxygen](Doxygen) | Generating HTML API documentation with a `Doxyfile` |
| [GenericQtProject](GenericQtProject) | A minimal Qt 6 Widgets CMake project to copy as a starting point |
| [ShowVersion](ShowVersion) | Passing the CMake `project(VERSION ...)` to C++ through `configure_file()` |

## Notes

- **Windows only:** Log4Qt, MemoryLeakDetectCRT, MemoryLeakDetectVLD and MiniDump use MSVC or Win32 APIs. ExternalCall starts `testApplication.exe`.
- **Log4Qt:** the prebuilt libraries in `Log4Qt/Log4Qt/lib` were built against Qt 5. Rebuild Log4Qt against Qt 6 and replace them before you build this example.
- **Hard-coded image paths:** BinarySerialization, GraphicsViewLayout and QImageToQJsonValue load images from `D:/`. Change the paths to images on your machine before you run them.

## License

The examples are released under the [MIT License](LICENSE).

The Log4Qt headers and prebuilt libraries in [Log4Qt/Log4Qt](Log4Qt/Log4Qt) are third-party code, copyright Log4Qt contributors, and are distributed under the [Apache License 2.0](Log4Qt/Log4Qt/LICENSE).

## Screenshots

<details>
<summary>CircularSlider</summary>

![CircularSlider](https://github.com/user-attachments/assets/4efcc5fc-62d3-4bff-bfd9-c2984f9d34b0)
</details>

<details>
<summary>Database</summary>

![Database](https://github.com/user-attachments/assets/d9a2d877-0252-4992-9a3a-7e030e3a4927)
</details>

<details>
<summary>Dialog</summary>

![Dialog](https://github.com/user-attachments/assets/a3ac45f6-24da-4d7c-abee-36024fd3a2b2)
</details>

<details>
<summary>GoogleTest</summary>

![GoogleTest](https://github.com/user-attachments/assets/1b0f4b01-85c0-4d08-95fb-b242911627a8)
</details>

<details>
<summary>LineChart</summary>

![LineChart](https://github.com/kangaroolove/Qt-examples/assets/16329871/a62050e8-d6f5-459f-9eea-c3b3885b564c)
</details>

<details>
<summary>Log4Qt</summary>

![Log4Qt](https://github.com/user-attachments/assets/7b09245c-ef78-4cb8-b7fe-391a891de17a)
</details>

<details>
<summary>Magnifier</summary>

<img width="1048" alt="Magnifier" src="https://github.com/user-attachments/assets/dd15ff26-493c-48e4-8d3a-9332cbdf089c" />
</details>

<details>
<summary>NavigateWidget</summary>

<img width="802" alt="NavigateWidget" src="https://github.com/user-attachments/assets/0a0933f3-ab06-4760-af26-e9e15ec75f99" />
</details>

<details>
<summary>RestartApplication</summary>

![RestartApplication](https://github.com/kangaroolove/Qt-examples/assets/16329871/3f489a56-e3aa-4c31-a5c4-2ecc5aa2325c)
</details>

<details>
<summary>SerialPort</summary>

![SerialPort](https://github.com/kangaroolove/Qt-examples/assets/16329871/5375480a-f6c0-4a61-a7e9-d41725e46490)
</details>

<details>
<summary>StateMachine</summary>

<img width="1124" height="650" alt="StateMachine" src="https://github.com/user-attachments/assets/d96dbae8-c2c6-4a88-a10f-b30a873b65b2" />
</details>

<details>
<summary>UnitTest</summary>

![UnitTest](https://github.com/user-attachments/assets/ccbc68e7-588a-4ef7-8067-f39869bbb2b2)
</details>

<details>
<summary>WriteFileSafely</summary>

<img width="422" height="572" alt="WriteFileSafely" src="https://github.com/user-attachments/assets/c7bfcec6-04bf-4124-8cbf-d23acc259812" />
</details>
