CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wconversion
CPPFLAGS ?= -Iinclude

TARGET := build/storm-sched
SOURCES := src/main.cpp src/scheduling.cpp
PAPER_BUILD_DIR := build/paper
LATEX ?= pdflatex
BIBTEX ?= bibtex

.PHONY: all test paper clean
all: $(TARGET)

$(TARGET): $(SOURCES) include/sched/scheduling.hpp
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@

test: $(TARGET)
	python3 tests/test_algorithms.py $(TARGET)

paper: $(PAPER_BUILD_DIR)/main.pdf

$(PAPER_BUILD_DIR)/main.pdf: paper/main.tex paper/references.bib
	mkdir -p $(PAPER_BUILD_DIR)
	cd paper && $(LATEX) -interaction=nonstopmode -halt-on-error -output-directory=../$(PAPER_BUILD_DIR) main.tex
	cd paper && $(BIBTEX) ../$(PAPER_BUILD_DIR)/main
	cd paper && $(LATEX) -interaction=nonstopmode -halt-on-error -output-directory=../$(PAPER_BUILD_DIR) main.tex
	cd paper && $(LATEX) -interaction=nonstopmode -halt-on-error -output-directory=../$(PAPER_BUILD_DIR) main.tex

clean:
	rm -rf build
