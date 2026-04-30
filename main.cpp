#include "httplib.h"
#include "json.hpp"
#include "solver.h"
#include <iostream>
#include <vector>

using json = nlohmann::json;

// Helper to add CORS headers
void addCORS(httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "Content-Type");
}

int main() {
    httplib::Server svr;


    svr.Options(".*", [](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        res.status = 204;
    });

    svr.Post("/solve", [](const httplib::Request& req, httplib::Response& res) {
        addCORS(res);
        try {
            auto body = json::parse(req.body);
            auto board = body["board"].get<std::vector<std::vector<int>>>();

            SudokuSolver solver;
            bool valid = solver.validateBoard(board);

            if (!valid) {
                json err;
                err["error"] = "Invalid puzzle: conflicting numbers detected";
                res.set_content(err.dump(), "application/json");
                return;
            }

            std::string difficulty = solver.getDifficulty(board);
            bool solved = solver.solve(board);

            json result;
            result["solved"] = solved;
            result["board"] = board;
            result["difficulty"] = difficulty;

            res.set_content(result.dump(), "application/json");

        } catch (std::exception& e) {
            json err;
            err["error"] = std::string("Parse error: ") + e.what();
            res.set_content(err.dump(), "application/json");
        }
    });

    svr.Post("/solve-steps", [](const httplib::Request& req, httplib::Response& res) {
        addCORS(res);
        try {
            auto body = json::parse(req.body);
            auto board = body["board"].get<std::vector<std::vector<int>>>();

            SudokuSolver solver;
            solver.recordSteps = true;

            bool valid = solver.validateBoard(board);
            if (!valid) {
                json err;
                err["error"] = "Invalid puzzle";
                res.set_content(err.dump(), "application/json");
                return;
            }

            bool solved = solver.solve(board);

            json stepsJson = json::array();
            for (auto& s : solver.steps) {
                json step;
                step["row"] = s.row;
                step["col"] = s.col;
                step["value"] = s.value;
                step["backtrack"] = s.backtrack;
                stepsJson.push_back(step);
            }

            json result;
            result["solved"] = solved;
            result["board"] = board;
            result["steps"] = stepsJson;
            result["difficulty"] = solver.getDifficulty(board);

            res.set_content(result.dump(), "application/json");

        } catch (std::exception& e) {
            json err;
            err["error"] = std::string("Parse error: ") + e.what();
            res.set_content(err.dump(), "application/json");
        }
    });

    // GET /health — simple ping
    svr.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        addCORS(res);
        res.set_content("{\"status\":\"ok\"}", "application/json");
    });

    std::cout << "🧩 Sudoku Solver Server running at http://localhost:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}
