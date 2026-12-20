Установите CMake и компилятор C++17. В папке проекта выполните cmake -S . -B build -DCMAKE_BUILD_TYPE=Release, затем cmake --build build --config Release.

На Linux и macOS запустите ./build/QuickSort, на Windows с Visual Studio — ./build/Release/QuickSort.exe. Для тестов выполните ctest --test-dir build -C Release --output-on-failure.

В Xcode откройте Lab3.xcodeproj, выберите схему QuickSort и нажмите Cmd+R.
