########################################################################
####################### Makefile Template ##############################
########################################################################

# Compiler settings - Can be customized.
CC = g++

# Check if the compiler is installed
ifeq ($(OS),Windows_NT)
	CHECK_CC := $(shell where $(CC) 2>nul)
else
	CHECK_CC := $(shell command -v $(CC) 2> /dev/null)
endif

ifeq ($(CHECK_CC),)
	$(error "Compiler '$(CC)' not found. Please install it.")
endif

CXXFLAGS = -std=c++11 -Wall
LDFLAGS = 

# Makefile settings - Can be customized.
APPNAME = Labyrinten
EXT = .cpp
SRCDIR = /home/amir/Desktop/My-all-Projects2-MyGames
BUILD_TYPE ?= release
OBJDIR = obj/$(BUILD_TYPE)
BINDIR = bin/$(BUILD_TYPE)
TESTDIR = tests
TESTAPP = $(BINDIR)/test_runner
TEST_LDFLAGS = -lgtest -lgtest_main -pthread
INSTALL_PREFIX ?= /usr/local
INSTALL_BIN = $(INSTALL_PREFIX)/bin
DOCDIR = docs
DOXYFILE = Doxyfile
BACKUP_DIR = backups
TIMESTAMP = $(shell date +%Y%m%d_%H%M%S)

# ANSI Color Codes
GREEN = \033[1;32m
RESET = \033[0m

# Define test sources and objects
TESTSRC = $(wildcard $(TESTDIR)/*$(EXT))
TESTOBJ = $(TESTSRC:$(TESTDIR)/%$(EXT)=$(OBJDIR)/tests/%.o)
TESTDEP = $(TESTOBJ:%.o=%.d)

ifeq ($(BUILD_TYPE),debug)
CXXFLAGS += -g -O0
else
CXXFLAGS += -O3
endif

############## Do not change anything from here downwards! #############
SRC = $(wildcard $(SRCDIR)/*$(EXT))
OBJ = $(SRC:$(SRCDIR)/%$(EXT)=$(OBJDIR)/%.o)
DEP = $(OBJ:%.o=%.d)
# OS Detection & Settings
ifeq ($(OS),Windows_NT)
	CLEAN_CMD = -rd /s /q obj bin $(DOCDIR) & del /Q $(APPNAME).tar.gz 2>nul
else
	CLEAN_CMD = rm -rf obj bin $(DOCDIR) $(APPNAME).tar.gz
endif

########################################################################
####################### Targets beginning here #########################
########################################################################

all: $(BINDIR)/$(APPNAME)

# Debug build
.PHONY: debug
debug:
	$(MAKE) all BUILD_TYPE=debug

# Release build
.PHONY: release
release:
	$(MAKE) all BUILD_TYPE=release

# Run the application
.PHONY: run
run: all
	./$(BINDIR)/$(APPNAME) $(ARGS)

# Build and run tests
.PHONY: test
test: $(TESTAPP)
	./$(TESTAPP)

# Install the application
.PHONY: install
install: all
	@install -d $(INSTALL_BIN)
	@install -m 755 $(BINDIR)/$(APPNAME) $(INSTALL_BIN)/$(APPNAME)

# Uninstall the application
.PHONY: uninstall
uninstall:
	@rm -f $(INSTALL_BIN)/$(APPNAME)

# Create distribution tarball
.PHONY: dist
dist:
	tar -czf $(APPNAME).tar.gz $(wildcard *$(EXT)) $(wildcard *.h) Makefile $(wildcard $(TESTDIR))

# Create a backup
.PHONY: backup
backup:
	@mkdir -p $(BACKUP_DIR)/$(TIMESTAMP)
	@cp -r $(wildcard *$(EXT)) $(wildcard *.h) Makefile $(wildcard $(TESTDIR)) $(BACKUP_DIR)/$(TIMESTAMP)
	@echo -e "$(GREEN)Backup created at $(BACKUP_DIR)/$(TIMESTAMP)$(RESET)"

# Generate documentation
.PHONY: docs
docs:
	doxygen $(DOXYFILE)

# Help target
.PHONY: help
help:
	@echo "Usage: make [target]"
	@echo ""
	@echo "Targets:"
	@echo "  all       Build the application (default: release)"
	@echo "  debug     Build with debug flags (-g -O0)"
	@echo "  release   Build with optimization flags (-O3)"
	@echo "  run       Build and run the application (use ARGS=\"...\" for arguments)"
	@echo "  test      Build and run the test suite"
	@echo "  install   Install the application to $(INSTALL_BIN)"
	@echo "  uninstall Remove the application from $(INSTALL_BIN)"
	@echo "  dist      Create a tar.gz archive of the source code"
	@echo "  backup    Copy source files to a timestamped backup directory"
	@echo "  docs      Generate documentation using Doxygen"
	@echo "  clean     Remove build directories"
	@echo "  help      Show this help message"

# Builds the app
$(BINDIR)/$(APPNAME): $(OBJ)
	@mkdir -p $(BINDIR)
	$(CC) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo -e "$(GREEN)Build Successful!$(RESET)"

# Builds the test app (excludes Game.o from app objects to avoid conflicts)
$(TESTAPP): $(TESTOBJ) $(filter-out $(OBJDIR)/Game.o, $(OBJ))
	@mkdir -p $(BINDIR)
	$(CC) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) $(TEST_LDFLAGS)

# Creates the dependecy rules
$(OBJDIR)/%.d: $(SRCDIR)/%$(EXT)
	@mkdir -p $(OBJDIR)
	@$(CC) $(CXXFLAGS) $< -MM -MT $(@:%.d=%.o) >$@

$(OBJDIR)/tests/%.d: $(TESTDIR)/%$(EXT)
	@mkdir -p $(OBJDIR)/tests
	@$(CC) $(CXXFLAGS) $< -MM -MT $(@:%.d=%.o) >$@

# Includes all .h files
-include $(DEP)
-include $(TESTDEP)

# Building rule for .o files and its .c/.cpp in combination with all .h
$(OBJDIR)/%.o: $(SRCDIR)/%$(EXT)
	@mkdir -p $(OBJDIR)
	@$(CC) $(CXXFLAGS) -o $@ -c $<
	@echo -e "$(GREEN)[ $$(ls -1 $(OBJDIR)/*.o 2>/dev/null | wc -l | tr -d ' ') / $(words $(SRC)) ]$(RESET) Compiled $<"

$(OBJDIR)/tests/%.o: $(TESTDIR)/%$(EXT)
	@mkdir -p $(OBJDIR)/tests
	@$(CC) $(CXXFLAGS) -o $@ -c $<
	@echo -e "$(GREEN)[ $$(ls -1 $(OBJDIR)/tests/*.o 2>/dev/null | wc -l | tr -d ' ') / $(words $(TESTSRC)) ]$(RESET) Compiled $<"

# Cleans complete project
.PHONY: clean
clean:
	$(CLEAN_CMD)