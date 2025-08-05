# Token Estimator Library Makefile

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -O3 -Wall -Wextra -fPIC
LDFLAGS = -shared

# Directories
SRCDIR = src
BUILDDIR = build
LIBDIR = lib

# Files
SOURCES = token_est.cpp
OBJECTS = $(BUILDDIR)/token_est.o
LIBRARY = $(LIBDIR)/libtoken_est.a
SHARED_LIB = $(LIBDIR)/libtoken_est.so

# Default target
all: $(LIBRARY) $(SHARED_LIB)

# Create directories
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(LIBDIR):
	mkdir -p $(LIBDIR)

# Compile object files
$(BUILDDIR)/token_est.o: token_est.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create static library
$(LIBRARY): $(OBJECTS) | $(LIBDIR)
	ar rcs $@ $^

# Create shared library
$(SHARED_LIB): $(OBJECTS) | $(LIBDIR)
	$(CXX) $(LDFLAGS) -o $@ $^

# Example program
example: $(LIBRARY)
	$(CXX) $(CXXFLAGS) -I. examples/example.cpp -L$(LIBDIR) -ltoken_est -o examples/example

# Direct compilation example (recommended)
example_direct:
	$(CXX) $(CXXFLAGS) -I. examples/example.cpp token_est.cpp -o examples/example

# Clean build files
clean:
	rm -rf $(BUILDDIR) $(LIBDIR)

# Install headers and library (optional)
install: $(LIBRARY) $(SHARED_LIB)
	mkdir -p /usr/local/include/token_est
	mkdir -p /usr/local/lib
	cp token_est.h /usr/local/include/token_est/
	cp $(LIBRARY) /usr/local/lib/
	cp $(SHARED_LIB) /usr/local/lib/

# Uninstall
uninstall:
	rm -rf /usr/local/include/token_est
	rm -f /usr/local/lib/libtoken_est.a
	rm -f /usr/local/lib/libtoken_est.so

.PHONY: all clean install uninstall example example_direct