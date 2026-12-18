# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "E:/CPP/hashBucket/test/..")
  file(MAKE_DIRECTORY "E:/CPP/hashBucket/test/..")
endif()
file(MAKE_DIRECTORY
  "E:/CPP/hashBucket/test/build/_deps/hashlib-build"
  "E:/CPP/hashBucket/test/build/_deps/hashlib-subbuild/hashlib-populate-prefix"
  "E:/CPP/hashBucket/test/build/_deps/hashlib-subbuild/hashlib-populate-prefix/tmp"
  "E:/CPP/hashBucket/test/build/_deps/hashlib-subbuild/hashlib-populate-prefix/src/hashlib-populate-stamp"
  "E:/CPP/hashBucket/test/build/_deps/hashlib-subbuild/hashlib-populate-prefix/src"
  "E:/CPP/hashBucket/test/build/_deps/hashlib-subbuild/hashlib-populate-prefix/src/hashlib-populate-stamp"
)

set(configSubDirs Debug)
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "E:/CPP/hashBucket/test/build/_deps/hashlib-subbuild/hashlib-populate-prefix/src/hashlib-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "E:/CPP/hashBucket/test/build/_deps/hashlib-subbuild/hashlib-populate-prefix/src/hashlib-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
