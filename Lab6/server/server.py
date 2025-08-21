from flask import Flask, jsonify, request
from flask_cors import CORS
from search_engine import SearchEngine
import urllib.parse

SE = None
app = Flask(__name__)
CORS(app)

@app.route("/query/<q>/<cnt>/<svd>/<k>", methods=["GET"])
def query(q, cnt, svd, k):
    global SE
    formatted = urllib.parse.unquote(q)
    formatted = formatted.replace('_', ' ')
    if svd == '1':
        return jsonify(SE.search(formatted, int(cnt), True, int(k))), 404
    else:
        return jsonify(SE.search(formatted, int(cnt), False)), 404



if __name__ == "__main__":
    if SE is None: SE = SearchEngine()
    app.run(debug=True, port=8080, use_reloader=False)