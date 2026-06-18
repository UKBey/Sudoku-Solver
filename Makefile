# Makefile for Sudoku AI Solver

CXX      := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -g
TARGET   := sudokuai
SRCS     := sudokuai.cpp sudokuClass.cpp
OBJS     := $(SRCS:.cpp=.o)
HEADERS  := sudokuClass.h

# Windows'ta çalıştırılabilir dosya .exe uzantılı olur.
# Shell'i acikca cmd.exe'ye sabitliyoruz; boylece make ister PowerShell
# ister Git Bash'ten cagrilsin "del" komutu her zaman calisir.
ifeq ($(OS),Windows_NT)
    EXE        := $(TARGET).exe
    RUN        := .\$(TARGET).exe
    RM         := del /Q
    SHELL      := cmd.exe
    .SHELLFLAGS := /c
else
    EXE := $(TARGET)
    RUN := ./$(TARGET)
    RM  := rm -f
endif

# Varsayilan hedef
all: $(EXE)

# Linkleme
$(EXE): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(EXE)

# Derleme (her .cpp icin .o)
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Derle ve calistir
run: $(EXE)
	$(RUN)

# Ara dosyalari ve cikti dosyasini temizle
clean:
	$(RM) $(OBJS) $(EXE)

.PHONY: all run clean
