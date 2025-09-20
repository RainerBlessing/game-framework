#!/bin/bash

# run_examples.sh - Helper script to run framework examples
#
# This script helps run the framework examples with proper setup

set -e

# Colors for output
GREEN='\033[0;32m'
BLUE='\033[0;34m'
RED='\033[0;31m'
NC='\033[0m' # No Color

# Script directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

echo -e "${BLUE}Framework Examples Runner${NC}"
echo "================================"

# Function to check if example exists
check_example() {
    local example_name="$1"
    local exe_path="$SCRIPT_DIR/$example_name/${example_name}_game"

    if [ -f "$exe_path" ]; then
        return 0
    else
        return 1
    fi
}

# Function to run an example
run_example() {
    local example_name="$1"
    local exe_path="$SCRIPT_DIR/$example_name/${example_name}_game"

    echo -e "${GREEN}Running $example_name example...${NC}"
    echo "Executable: $exe_path"
    echo "Working directory: $SCRIPT_DIR"
    echo

    cd "$SCRIPT_DIR"

    if [ -f "$exe_path" ]; then
        echo "Starting $example_name..."
        echo "Press Ctrl+C to stop"
        echo
        "$exe_path"
    else
        echo -e "${RED}Error: $example_name example not found!${NC}"
        echo "Please build the examples first:"
        echo "  cd $PROJECT_ROOT"
        echo "  make examples"
        return 1
    fi
}

# Show usage
usage() {
    echo "Usage: $0 [example_name]"
    echo
    echo "Available examples:"

    if check_example "minimal"; then
        echo "  minimal  - Basic framework usage example"
    else
        echo "  minimal  - (not built)"
    fi

    if check_example "pong"; then
        echo "  pong     - Pong game example"
    else
        echo "  pong     - (not built yet)"
    fi

    if check_example "snake"; then
        echo "  snake    - Snake game example"
    else
        echo "  snake    - (not built yet)"
    fi

    echo
    echo "Examples:"
    echo "  $0 minimal    # Run minimal example"
    echo "  $0            # Show this help"
    echo
    echo "To build examples:"
    echo "  cd $PROJECT_ROOT"
    echo "  make examples"
}

# Main script logic
if [ $# -eq 0 ]; then
    usage
    exit 0
fi

case "$1" in
    minimal)
        run_example "minimal"
        ;;
    pong)
        run_example "pong"
        ;;
    snake)
        run_example "snake"
        ;;
    -h|--help)
        usage
        ;;
    *)
        echo -e "${RED}Unknown example: $1${NC}"
        echo
        usage
        exit 1
        ;;
esac