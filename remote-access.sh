#!/bin/bash

# AI Search Engine - Remote Access Setup
# This script helps you expose your local server to the internet using tunneling services

echo "========================================"
echo "AI Search Engine - Remote Access Setup"
echo "========================================"
echo ""

# Check if server is already running on port 8080
if lsof -Pi :8080 -sTCP:LISTEN -t >/dev/null 2>&1 ; then
    echo "✓ Server is running on port 8080"
else
    echo "⚠ Warning: Server doesn't appear to be running on port 8080"
    echo "Please start the server first with: cd backend && ./server"
    echo ""
    read -p "Continue anyway? (y/n) " -n 1 -r
    echo ""
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        exit 1
    fi
fi

echo ""
echo "Choose a tunneling service:"
echo "1) ngrok (Recommended - requires free account)"
echo "2) localtunnel (No account needed)"
echo "3) cloudflared (Cloudflare Tunnel - no account needed)"
echo ""
read -p "Enter your choice (1-3): " choice

case $choice in
    1)
        echo ""
        echo "Setting up ngrok tunnel..."

        # Check if ngrok is installed
        if ! command -v ngrok &> /dev/null; then
            echo ""
            echo "ngrok is not installed. Installing..."
            echo ""

            # Detect OS
            if [[ "$OSTYPE" == "linux-gnu"* ]]; then
                echo "Downloading ngrok for Linux..."
                curl -s https://ngrok-agent.s3.amazonaws.com/ngrok.asc | sudo tee /etc/apt/trusted.gpg.d/ngrok.asc >/dev/null
                echo "deb https://ngrok-agent.s3.amazonaws.com buster main" | sudo tee /etc/apt/sources.list.d/ngrok.list
                sudo apt update && sudo apt install ngrok
            elif [[ "$OSTYPE" == "darwin"* ]]; then
                echo "Installing ngrok via Homebrew..."
                brew install ngrok/ngrok/ngrok
            else
                echo "Please install ngrok manually from: https://ngrok.com/download"
                exit 1
            fi
        fi

        echo ""
        echo "Starting ngrok tunnel on port 8080..."
        echo ""
        echo "Important: If this is your first time using ngrok, you need to:"
        echo "1. Sign up at https://dashboard.ngrok.com/signup"
        echo "2. Get your authtoken from https://dashboard.ngrok.com/get-started/your-authtoken"
        echo "3. Run: ngrok config add-authtoken YOUR_TOKEN"
        echo ""
        echo "Starting tunnel..."
        echo "Press Ctrl+C to stop the tunnel"
        echo ""

        ngrok http 8080
        ;;

    2)
        echo ""
        echo "Setting up localtunnel..."

        # Check if localtunnel is installed
        if ! command -v lt &> /dev/null; then
            echo ""
            echo "localtunnel is not installed. Installing via npm..."

            # Check if npm is installed
            if ! command -v npm &> /dev/null; then
                echo "npm is not installed. Please install Node.js first:"
                echo "Ubuntu/Debian: sudo apt install nodejs npm"
                echo "macOS: brew install node"
                exit 1
            fi

            sudo npm install -g localtunnel
        fi

        echo ""
        echo "Starting localtunnel on port 8080..."
        echo ""
        echo "Your tunnel URL will be displayed below."
        echo "Note: The URL changes each time you restart the tunnel."
        echo "Press Ctrl+C to stop the tunnel"
        echo ""

        lt --port 8080
        ;;

    3)
        echo ""
        echo "Setting up Cloudflare Tunnel..."

        # Check if cloudflared is installed
        if ! command -v cloudflared &> /dev/null; then
            echo ""
            echo "cloudflared is not installed. Installing..."

            if [[ "$OSTYPE" == "linux-gnu"* ]]; then
                echo "Downloading cloudflared for Linux..."
                wget -q https://github.com/cloudflare/cloudflared/releases/latest/download/cloudflared-linux-amd64.deb
                sudo dpkg -i cloudflared-linux-amd64.deb
                rm cloudflared-linux-amd64.deb
            elif [[ "$OSTYPE" == "darwin"* ]]; then
                echo "Installing cloudflared via Homebrew..."
                brew install cloudflared
            else
                echo "Please install cloudflared manually from: https://developers.cloudflare.com/cloudflare-one/connections/connect-apps/install-and-setup/installation/"
                exit 1
            fi
        fi

        echo ""
        echo "Starting Cloudflare Tunnel on port 8080..."
        echo ""
        echo "Your tunnel URL will be displayed below."
        echo "Press Ctrl+C to stop the tunnel"
        echo ""

        cloudflared tunnel --url http://localhost:8080
        ;;

    *)
        echo "Invalid choice. Exiting."
        exit 1
        ;;
esac
