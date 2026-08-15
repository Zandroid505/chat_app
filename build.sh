if [[ ${1,,} -eq "debug" ]]; then
  cmake -S . -B build-debug/ -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=on
  cd build-debug
  make
else
  cmake -S . -B build-release/
  cd build-release
  make
fi
