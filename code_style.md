# Using clang-format to format your source code

This repository contains a configuration file for the `clang-format` tool. The code format is based on the Mozilla rules for C++ with CS 455/456 specific changes. To check your source code's format:

* Make sure you are in your topic branch
* Change into the repo folder with your source code
* Type `clang-format filename.cpp`
* The formatted source code will be displayed on stdout

If you only want to see the formatting issues, type `clang-format --dry-run filename.cpp`

If you want clang-format to edit (automatically format) your file, type `clang-format -i filename.cpp` 

The above commands will format the whole file which could introduce formatting changes not related to your code changes. To avoid this, do the following:

* Make sure you are in your topic branch
* Change into the repo folder with your source code
* Edit files and stage your changes using `git add`
* Type `git clang-format` to format lines that differ between the working directory and HEAD
* Type `git diff` to view the formatting changes
* Type `git add` to keep the formatting changes

Type `clang-format --help` or `git clang-format --help` for more information on these commands.

