SHELL := /bin/bash

.PHONY: build clean
.SILENT: build clean

build:
	find . -type f -name "*.cpp" | while read -r path ; do \
		out_path=$${path%???};                             \
		out_path+="out";                                   \
		echo "Compiling $$path into $$out_path ...";       \
		clang++ --std=c++23 $$path -o $$out_path;          \
	done;

clean:
	rm -f ch4/*.out
