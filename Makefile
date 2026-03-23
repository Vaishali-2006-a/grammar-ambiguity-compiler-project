# ═══════════════════════════════════════════════
#  Makefile for Grammar Ambiguity Detector
# ═══════════════════════════════════════════════

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

TARGET   = grammar_detector

SRCS     = main.cpp \
           grammar.cpp \
           utils.cpp \
           left_recursion.cpp \
           left_factoring.cpp \
           first_follow.cpp \
           ll1_table.cpp \
           ambiguity.cpp

OBJS     = $(SRCS:.cpp=.o)

# ── Default target ───────────────────────────
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build successful: ./$(TARGET)"

# ── Compile each .cpp to .o ──────────────────
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ── Clean ────────────────────────────────────
clean:
	rm -f $(OBJS) $(TARGET)

# ── Run ──────────────────────────────────────
run: all
	./$(TARGET)

.PHONY: all clean run
