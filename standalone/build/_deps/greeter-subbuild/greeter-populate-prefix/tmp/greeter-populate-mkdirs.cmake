# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "E:/CPP/hashBucket/standalone/..")
  file(MAKE_DIRECTORY "E:/CPP/hashBucket/standalone/..")
endif()
file(MAKE_DIRECTORY
  "E:/CPP/hashBucket/standalone/build/_deps/greeter-build"
  "E:/CPP/hashBucket/standalone/build/_deps/greeter-subbuild/greeter-populate-prefix"
  "E:/CPP/hashBucket/standalone/build/_deps/greeter-subbuild/greeter-populate-prefix/tmp"
  "E:/CPP/hashBucket/standalone/build/_deps/greeter-subbuild/greeter-populate-prefix/src/greeter-populate-stamp"
  "E:/CPP/hashBucket/standalone/build/_deps/greeter-subbuild/greeter-populate-prefix/src"
  "E:/CPP/hashBucket/standalone/build/_deps/greeter-subbuild/greeter-populate-prefix/src/greeter-populate-stamp"
)

set(configSubDirs Debug)
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "E:/CPP/hashBucket/standalone/build/_deps/greeter-subbuild/greeter-populate-prefix/src/greeter-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "E:/CPP/hashBucket/standalone/build/_deps/greeter-subbuild/greeter-populate-prefix/src/greeter-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
