#!/bin/bash

# AI Search Engine - Quick Start Script

echo "================================"
echo "AI Search Engine - Quick Start"
echo "================================"
echo ""

# Check if running from project root
if [ ! -d "backend" ] || [ ! -d "frontend" ] || [ ! -d "config" ]; then
    echo "Error: Please run this script from the ai-search-engine directory"
    exit 1
fi

# Check dependencies
echo "Checking dependencies..."
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ not found. Please install build-essential"
    echo "Run: sudo apt-get install build-essential libcurl4-openssl-dev"
    exit 1
fi

if ! pkg-config --exists libcurl 2>/dev/null; then
    echo "Error: libcurl not found. Please install libcurl4-openssl-dev"
    echo "Run: sudo apt-get install libcurl4-openssl-dev"
    exit 1
fi

echo "✓ Dependencies OK"
echo ""

# Check API configuration
echo "Checking API configuration..."
if grep -q "YOUR_API_KEY_HERE" config/api_config.json; then
    echo "⚠ Warning: API key not configured!"
    echo "Please edit config/api_config.json and add your API key"
    echo ""
    read -p "Continue anyway? (y/n) " -n 1 -r
    echo ""
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        exit 1
    fi
else
    echo "✓ API configuration OK"
fi
echo ""

# Build backend
echo "Building backend server..."
cd backend

if [ ! -f "server" ] || [ "server.cpp" -nt "server" ]; then
    make clean
    make
    if [ $? -ne 0 ]; then
        echo "Error: Build failed"
        exit 1
    fi
else
    echo "✓ Server already built"
fi

echo ""
echo "================================"
echo "Starting AI Search Engine..."
echo "================================"
echo ""
echo "Server will start on: http://localhost:8080"
echo "Press Ctrl+C to stop the server"
echo ""

# Run the server
./server
