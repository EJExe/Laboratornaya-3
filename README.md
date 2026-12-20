На Windows установите Visual Studio Community с компонентом «Разработка классических приложений на C++» и CMake. Скачайте и распакуйте репозиторий. Откройте терминал в папке с CMakeLists.txt.

Выполните cmake -S . -B build, затем cmake --build build --config Release и .\build\Release\QuickSort.exe. Для тестов выполните ctest --test-dir build -C Release --output-on-failure.

На Linux и macOS нужны CMake и компилятор C++17. Выполните cmake -S . -B build -DCMAKE_BUILD_TYPE=Release, затем cmake --build build и ./build/QuickSort.

В Xcode откройте Lab3.xcodeproj, выберите схему QuickSort и нажмите Cmd+R.
