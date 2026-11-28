# How the project is organized

## Problem model

Represent each location as a vertex. Represent each possible road, pipe, or cable as an undirected edge with an estimated cost. The planner searches for a set of edges that connects the locations at the lowest total cost without adding cycles.

If there is no possible path between two groups of locations, a single network cannot connect them. The result is then a minimum spanning forest, and the application reports the remaining components instead of implying that the whole network is connected.

## Data flow

```text
Sites + candidate links + estimated costs
                  │
          Weighted graph model
            ┌─────┴─────┐
        Kruskal       Prim
        + DSU       + min-heap
            └─────┬─────┘
          Compare total cost
                  │
       Draw selected links and
       report connectivity checks
```

The browser implementation lives in `frontend/js/app.js`. The separate C++ implementation is in `backend/cpp/main.cpp`. They implement the same graph problem independently so the C++ output and the browser result can be compared.

## Why the website has no database

GitHub Pages hosts static files, so the browser version has no server API or database. The draft worksheet is saved in that browser's local storage. It does not sync across devices. Adding shared projects, user accounts, or durable multi-user storage would require a separate backend and database service.

## Limits of the model

An MST assumes every supplied link is feasible and that costs are directly comparable. Real infrastructure planning may need geospatial routing, terrain, capacity, demand, pressure or voltage, land access, constructability, permitting, lifecycle costs, and uncertainty. Those constraints are not represented here and would require validated domain data before the results could support engineering decisions.
