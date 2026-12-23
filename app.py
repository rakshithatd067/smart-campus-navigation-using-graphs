import heapq
from flask import Flask, jsonify, request

app = Flask(__name__, static_folder="static")

PLACES = ["Main Gate","Admin Block","Library","ISE Block","CSE Block","Sports Complex",
          "Auditorium","EC Block","BCA Block","Civil Block","MCA Block","Pharmacy Block",
          "Hospital","BSc Nursing","School","Canteen","Store"]
EDGES = [(0,1,50),(1,2,70),(2,3,80),(3,4,100),(4,6,100),(0,2,150),(1,3,200),(2,4,220),
         (4,5,150),(5,6,200),(0,14,60),(0,16,40),(1,15,60),(16,15,50),(4,7,70),(3,8,90),
         (6,10,80),(7,9,80),(10,9,90),(9,11,100),(11,12,60),(12,13,50),(10,13,90)]
GRAPH = [{} for _ in PLACES]
for u, v, d in EDGES:
    GRAPH[u][v] = GRAPH[v][u] = d

def place(name):
    value = request.args.get(name, type=int)
    return value if value is not None and 0 <= value < len(PLACES) else None

@app.get("/")
def home():
    return app.send_static_file("index.html")

@app.get("/api/route")
def route():
    s, t = place("from"), place("to")
    if s is None or t is None:
        return jsonify(error="Invalid place"), 400
    queue, seen = [(0, s, [s])], set()
    while queue:
        dist, u, path = heapq.heappop(queue)
        if u == t:
            return jsonify(path=path, distance=dist)
        if u in seen:
            continue
        seen.add(u)
        for v, d in GRAPH[u].items():
            heapq.heappush(queue, (dist + d, v, path + [v]))
    return jsonify(error="No route"), 404

@app.get("/api/traverse")
def traverse():
    s, kind = place("from"), request.args.get("type")
    if s is None or kind not in ("bfs", "dfs"):
        return jsonify(error="Invalid request"), 400
    if kind == "bfs":
        order = [s]
        for u in order:
            order += [v for v in sorted(GRAPH[u]) if v not in order]
    else:
        order = []
        def dfs(u):
            order.append(u)
            for v in sorted(GRAPH[u]):
                if v not in order:
                    dfs(v)
        dfs(s)
    return jsonify(order=order)

if __name__ == "__main__":
    app.run(debug=True)
