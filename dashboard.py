from http.server import HTTPServer, BaseHTTPRequestHandler
import json
import time
import os

class DashboardHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        # Read data from JSON file created by C program
        try:
            with open('dashboard_data.json', 'r') as f:
                data = json.load(f)
        except:
            # Default data if file doesn't exist
            data = {
                'total_restarts': 0,
                'crash_count': 0,
                'status': 'starting', 
                'current_pid': 0,
                'strategy': 'restart',
                'success_rate': 100.0
            }
        
        
        html = f'''
        <!DOCTYPE html>
        <html>
        <head>
            <title>AI Process Monitor</title>
            <meta http-equiv="refresh" content="2">
            <style>
                body {{ font-family: 'Segoe UI', Arial, sans-serif; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); margin: 0; padding: 20px; color: white; min-height: 100vh; }}
                .container {{ max-width: 800px; margin: 0 auto; background: rgba(255,255,255,0.1); backdrop-filter: blur(10px); border-radius: 15px; padding: 30px; box-shadow: 0 8px 32px rgba(0,0,0,0.3); }}
                .header {{ text-align: center; margin-bottom: 30px; }}
                .metrics {{ display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 15px; margin: 25px 0; }}
                .metric-card {{ background: rgba(255,255,255,0.2); padding: 20px; border-radius: 10px; text-align: center; }}
                .service-status {{ background: rgba(255,255,255,0.15); padding: 25px; border-radius: 12px; margin: 20px 0; border-left: 5px solid; }}
                .running {{ border-left-color: #00ff88; }}
                .crashed {{ border-left-color: #ff4444; animation: pulse 1s infinite; }}
                .restarting {{ border-left-color: #ffaa00; }}
                @keyframes pulse {{ 0% {{ opacity: 1; }} 50% {{ opacity: 0.7; }} 100% {{ opacity: 1; }} }}
                h1 {{ margin: 0; font-size: 2.5em; }}
                h2 {{ margin: 0; font-size: 1.8em; }}
                h3 {{ margin: 0 0 10px 0; }}
                .value {{ font-size: 1.5em; font-weight: bold; margin: 5px 0; }}
                .strategy {{ background: rgba(255,255,255,0.3); padding: 10px; border-radius: 8px; margin-top: 10px; }}
            </style>
        </head>
        <body>
            <div class="container">
                <div class="header">
                    <h1> AI Process Orchestrator</h1>
                    <p>Real-time Service Monitoring Dashboard</p>
                </div>
                
                <div class="metrics">
                    <div class="metric-card"><h3>Total Restarts</h3><div class="value">{data['total_restarts']}</div></div>
                    <div class="metric-card"><h3>Crash Count</h3><div class="value">{data['crash_count']}</div></div>
                    <div class="metric-card"><h3>Success Rate</h3><div class="value">{data['success_rate']:.1f}%</div></div>
                    <div class="metric-card"><h3>Current PID</h3><div class="value">{data['current_pid']}</div></div>
                </div>
                
                
                    <h2> Service Status: {data['status']}</h2>
                    <div class="strategy">
                        <strong>Recovery Strategy:</strong> {data['strategy']}
                    </div>
                
                
                <div style="text-align: center; margin-top: 30px; opacity: 0.8;">
                    <small>Last updated: {int(time.time())} | Auto-refreshing every 2 seconds</small>
                </div>
            </div>
        </body>
        </html>
        '''
        
        self.send_response(200)
        self.send_header('Content-type', 'text/html')
        self.end_headers()
        self.wfile.write(html.encode())

def start_dashboard():
    server = HTTPServer(('localhost', 8080), DashboardHandler)
    print("✅ Python Dashboard running at: http://localhost:8080")
    print("   Now run: ./orchestrator.exe")
    print("   Press Ctrl+C to stop the dashboard")
    server.serve_forever()

if __name__ == '__main__':
    start_dashboard()