import http.server
import json
import os
import socketserver
import sys
from loanease.calculator import LoanInput, TenureUnit, calculate_loan_summary
from loanease.formatter import format_currency

PORT = 8080
WEB_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "web")


class LoanEaseHandler(http.server.SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=WEB_DIR, **kwargs)

    def do_POST(self):
        if self.path == "/api/calculate":
            content_length = int(self.headers.get("Content-Length", 0))
            body = self.rfile.read(content_length).decode("utf-8")
            try:
                data = json.loads(body)
                principal = float(data["principal"])
                rate = float(data["annual_interest_rate"])
                tenure_val = float(data["tenure_value"])
                tenure_unit_str = str(data.get("tenure_unit", "years")).lower()
                tenure_unit = TenureUnit.MONTHS if "month" in tenure_unit_str or tenure_unit_str == "2" else TenureUnit.YEARS

                inp = LoanInput(
                    principal=principal,
                    annual_interest_rate=rate,
                    tenure_value=tenure_val,
                    tenure_unit=tenure_unit,
                )
                summary = calculate_loan_summary(inp)

                response_data = {
                    "success": True,
                    "summary": {
                        "principal": summary.principal,
                        "annual_interest_rate": summary.annual_interest_rate,
                        "tenure_months": summary.tenure_months,
                        "monthly_emi": summary.monthly_emi,
                        "total_payment": summary.total_payment,
                        "total_interest": summary.total_interest,
                        "formatted": {
                            "principal": format_currency(summary.principal),
                            "monthly_emi": format_currency(summary.monthly_emi),
                            "total_interest": format_currency(summary.total_interest),
                            "total_payment": format_currency(summary.total_payment),
                        },
                    },
                }
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.end_headers()
                self.wfile.write(json.dumps(response_data).encode("utf-8"))
            except Exception as e:
                self.send_response(400)
                self.send_header("Content-Type", "application/json")
                self.end_headers()
                self.wfile.write(json.dumps({"success": False, "error": str(e)}).encode("utf-8"))
            return

        super().do_POST()


def run():
    socketserver.TCPServer.allow_reuse_address = True
    with socketserver.TCPServer(("0.0.0.0", PORT), LoanEaseHandler) as httpd:
        print(f"EMI Calculator server running at http://localhost:{PORT}/")
        try:
            httpd.serve_forever()
        except KeyboardInterrupt:
            print("\nShutting down server.")
            httpd.shutdown()


if __name__ == "__main__":
    run()
