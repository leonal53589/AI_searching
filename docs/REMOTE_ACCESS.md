# Remote Access Guide

This guide explains how to make your AI Search Engine accessible from anywhere on the internet, not just your local network.

## Overview

By default, the server runs on `localhost:8080`, accessible only from your computer. To access it from any device worldwide, you need to expose your local server to the internet using a tunneling service.

## Quick Start

### 1. Enable Authentication (Recommended for Remote Access)

Edit `config/api_config.json`:

```json
{
    "enable_auth": true,
    "auth_username": "your_username",
    "auth_password": "your_strong_password"
}
```

Restart the server after making changes.

### 2. Start Your Server (Terminal 1)

```bash
# From the ai-search-engine directory
./start.sh
```

Keep this terminal running - do not close it.

### 3. Run the Remote Access Script (Terminal 2)

Open a **NEW terminal window** and run:

```bash
# From the ai-search-engine directory
./remote-access.sh
```

Choose your preferred tunneling service (ngrok, localtunnel, or cloudflared).

### 4. Access Your Public URL

The script will display a public URL like:
- ngrok: `https://abc123.ngrok.io`
- localtunnel: `https://random-words-1234.loca.lt`
- cloudflared: `https://random-string.trycloudflare.com`

Click or share this URL with anyone to give them access to your search engine!

**Important:** Both terminals must stay open:
- Terminal 1: Running the server (`./start.sh`)
- Terminal 2: Running the tunnel (`./remote-access.sh`)

Press `Ctrl+C` in either terminal to stop that service.

## Tunneling Services Comparison

| Service       | Free Tier | Account Required | URL Format                    | Pros                           |
|---------------|-----------|------------------|-------------------------------|--------------------------------|
| **ngrok**     | Yes       | Yes              | `https://xxx.ngrok.io`        | Reliable, custom domains       |
| **localtunnel**| Yes      | No               | `https://xxx.loca.lt`         | No signup, simple              |
| **cloudflared**| Yes      | No               | `https://xxx.trycloudflare.com`| Fast, Cloudflare network      |

## Detailed Setup Instructions

### Option 1: ngrok (Recommended)

**Advantages:**
- Most reliable
- Custom domains available (paid)
- Persistent URLs (paid)
- Great for production use

**Setup:**

1. **Sign up for ngrok:**
   - Visit https://dashboard.ngrok.com/signup
   - Create a free account

2. **Get your auth token:**
   - Go to https://dashboard.ngrok.com/get-started/your-authtoken
   - Copy your auth token

3. **Install ngrok:**
   ```bash
   # Ubuntu/Debian
   curl -s https://ngrok-agent.s3.amazonaws.com/ngrok.asc | sudo tee /etc/apt/trusted.gpg.d/ngrok.asc >/dev/null
   echo "deb https://ngrok-agent.s3.amazonaws.com buster main" | sudo tee /etc/apt/sources.list.d/ngrok.list
   sudo apt update && sudo apt install ngrok

   # macOS
   brew install ngrok/ngrok/ngrok
   ```

4. **Add your auth token:**
   ```bash
   ngrok config add-authtoken YOUR_TOKEN_HERE
   ```

5. **Start the tunnel:**
   ```bash
   ./remote-access.sh
   # Select option 1 (ngrok)
   ```

   Or manually:
   ```bash
   ngrok http 8080
   ```

6. **Access your URL:**
   - ngrok will display a URL like `https://abc123.ngrok.io`
   - Share this URL with anyone!

### Option 2: localtunnel

**Advantages:**
- No account needed
- Quick setup
- Perfect for testing

**Setup:**

1. **Install Node.js (if not installed):**
   ```bash
   # Ubuntu/Debian
   sudo apt install nodejs npm

   # macOS
   brew install node
   ```

2. **Install localtunnel:**
   ```bash
   sudo npm install -g localtunnel
   ```

3. **Start the tunnel:**
   ```bash
   ./remote-access.sh
   # Select option 2 (localtunnel)
   ```

   Or manually:
   ```bash
   lt --port 8080
   ```

4. **Access your URL:**
   - localtunnel will display a URL like `https://random-words.loca.lt`
   - First-time visitors may see a page asking them to click a button

### Option 3: Cloudflare Tunnel

**Advantages:**
- No account needed for basic use
- Uses Cloudflare's global network
- Fast and reliable

**Setup:**

1. **Install cloudflared:**
   ```bash
   # Ubuntu/Debian
   wget -q https://github.com/cloudflare/cloudflared/releases/latest/download/cloudflared-linux-amd64.deb
   sudo dpkg -i cloudflared-linux-amd64.deb
   rm cloudflared-linux-amd64.deb

   # macOS
   brew install cloudflared
   ```

2. **Start the tunnel:**
   ```bash
   ./remote-access.sh
   # Select option 3 (cloudflared)
   ```

   Or manually:
   ```bash
   cloudflared tunnel --url http://localhost:8080
   ```

3. **Access your URL:**
   - cloudflared will display a URL like `https://random.trycloudflare.com`

## Authentication Setup

When exposing your server to the internet, **authentication is highly recommended** to prevent unauthorized access.

### Enable Authentication

1. Edit `config/api_config.json`:
   ```json
   {
       "api_url": "https://api.deepseek.com/v1/chat/completions",
       "api_key": "your-api-key",
       "model": "deepseek-chat",
       "enable_auth": true,
       "auth_username": "admin",
       "auth_password": "MySecurePassword123!"
   }
   ```

2. Restart the server:
   ```bash
   ./start.sh
   ```

3. When accessing the URL, users will be prompted for username and password.

### Choosing a Strong Password

- Use at least 12 characters
- Mix uppercase, lowercase, numbers, and symbols
- Don't use common words or personal information
- Example: `P@ssw0rd!2024#Secure`

## Security Best Practices

1. **Always use authentication** when exposing to the internet
2. **Use HTTPS** - All tunneling services provide HTTPS automatically
3. **Protect your API keys** - Keep `api_config.json` secure
4. **Monitor access logs** - Check server console for suspicious activity
5. **Use strong passwords** - Don't use default credentials
6. **Limit sharing** - Only share URLs with trusted individuals
7. **Stop the tunnel** when not in use - Press Ctrl+C to stop

## Accessing from Different Devices

Once you have a public URL, you can access your search engine from:

### Desktop/Laptop
1. Open any web browser
2. Navigate to your tunnel URL (e.g., `https://abc123.ngrok.io`)
3. Enter username and password if prompted
4. Start searching!

### Mobile Phone/Tablet
1. Open Safari (iOS) or Chrome (Android)
2. Navigate to your tunnel URL
3. Enter credentials if prompted
4. Use the search engine just like on desktop

### Share with Others
- Simply send the URL to anyone
- They can access it from any device with internet
- They'll need the username/password if authentication is enabled

## Troubleshooting

### Tunnel Won't Start

**Problem:** "Address already in use" or similar error

**Solution:**
- Make sure the server is running first (`./start.sh`)
- Check if another tunnel is already running
- Try a different tunneling service

### Can't Access the URL

**Problem:** URL loads but shows error or nothing

**Solution:**
- Verify your server is running on port 8080
- Check firewall settings on your computer
- Try accessing `http://localhost:8080` first
- Restart both server and tunnel

### Authentication Not Working

**Problem:** Still accessible without password

**Solution:**
- Verify `enable_auth` is set to `true` in config
- Restart the server after changing config
- Clear browser cache/cookies
- Check server logs for "Authentication: Enabled"

### Slow Performance

**Problem:** Search results take too long

**Solution:**
- This is normal for free tunnel services
- Upgrade to paid ngrok for better performance
- Use cloudflared for generally better speed
- Check your internet connection

## Advanced: Custom Domains (ngrok)

With ngrok paid plans, you can use custom domains:

1. Upgrade to ngrok Pro or higher
2. Add your custom domain in ngrok dashboard
3. Run: `ngrok http --domain=yourdomain.com 8080`

## Stopping Remote Access

To stop sharing your server:

1. Press `Ctrl+C` in the tunnel terminal
2. The public URL will immediately stop working
3. Your server will still run locally
4. To stop the server too: Press `Ctrl+C` in server terminal

## Cost Comparison

All three options are free for basic use:

- **ngrok Free:** 1 tunnel, random URLs, bandwidth limits
- **ngrok Pro:** $8/month - Custom domains, more tunnels
- **localtunnel:** Free, unlimited use
- **cloudflared:** Free, unlimited use

## Frequently Asked Questions

**Q: Will the URL stay the same?**
- ngrok free: No, changes each restart
- localtunnel: No, random each time
- cloudflared: No, random each time
- ngrok paid: Yes, can use custom domains

**Q: Is my data secure?**
- Yes, all tunneling services use HTTPS encryption
- Add authentication for extra security

**Q: Can I use this for production?**
- Free tiers are for development/testing
- For production, consider ngrok paid or proper hosting

**Q: How many people can access at once?**
- Depends on your computer and internet speed
- Free tiers typically handle 5-10 concurrent users
- Limited by your API rate limits

**Q: Will it work if I close my laptop?**
- No, your server must keep running
- Consider using a cloud server for 24/7 availability

---

For more information, see:
- [Main README](../README.md)
- [Quick Start Guide](QUICKSTART.md)
- [中文文档](../README_CN.md)
