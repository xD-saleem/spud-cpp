buildRelease:
		cmake -B build -S . \
			-DCMAKE_TOOLCHAIN_FILE=/home/slim/vcpkg/scripts/buildsystems/vcpkg.cmake \
			-DCMAKE_EXPORT_COMPILE_COMMANDS=1
		make -C build

buildDebug:
		cmake -B build -S . \
			-DCMAKE_TOOLCHAIN_FILE=/home/slim/vcpkg/scripts/buildsystems/vcpkg.cmake \
			-DCMAKE_BUILD_TYPE=Debug \
			-DCMAKE_EXPORT_COMPILE_COMMANDS=1
		make -C build

run:
	./build/main

test:
		make buildRelease && ./build/tests

buildrun:
		make buildRelease && ./build/main

ci-build:
	 cmake -B build -S . \
		 -DCMAKE_TOOLCHAIN_FILE=${{ github.workspace }}/vcpkg/scripts/buildsystems/vcpkg.cmake \
		 -DCMAKE_EXPORT_COMPILE_COMMANDS=1
	 make -C build

ci-tests:
	echo "running tests" &&  ./build/tests


