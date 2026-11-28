# Infrastructure Network Optimizer

A small planning worksheet for comparing candidate connections between infrastructure sites. Enter the sites, list possible links and their estimated costs, then calculate the lowest-cost set of links that connects them.

The project has two ways to use the same graph problem: a browser worksheet for visual planning, and a C++ command-line program for working through the algorithms.

## Start here

- **Want to use the planner?** Open [`frontend/index.html`](frontend/index.html) in a browser or run the local server described in [`frontend/README.md`](frontend/README.md).
- **Want to build the C++ program?** Start with [`backend/cpp/README.md`](backend/cpp/README.md).
- **Want to understand how the folders fit together?** Read [`docs/architecture.md`](docs/architecture.md).
- **Want to deploy the website?** Follow [Deployment](#deploy-the-website) below.

## Repository map

```text
.
├── frontend/                 Browser-based planning worksheet
│   ├── index.html            Page structure and accessible labels
│   ├── css/styles.css        Layout, colours, print and mobile styles
│   ├── js/app.js             Editable graph and browser algorithms
│   └── README.md             How to run the worksheet locally
├── backend/
│   └── cpp/                  Standalone C++17 command-line planner
│       ├── main.cpp
│       ├── sample-input.txt
│       └── README.md         Build steps and input format
├── docs/
│   └── architecture.md       Graph model, algorithm flow and project limits
└── .github/workflows/
    └── pages.yml             Publish the frontend with GitHub Pages
```

## What the planner does

- Loads two example water-network layouts or starts with a blank worksheet.
- Lets you rename sites and edit candidate links and costs.
- Draws the candidate graph and highlights the links in the least-cost plan.
- Runs Kruskal with Disjoint Set Union and checks the result with Prim.
- Reports when the supplied links cannot connect every site.
- Flags selected links whose removal disconnects the proposed network.
- Saves the current worksheet in the browser and exports a printable text summary.

The cost and route are only as reliable as the values entered. The tool does not model distance from GIS, terrain, pressure, capacity, land access, construction quantities, lifecycle cost, or permits. Use it to explore graph connectivity and compare draft costs, not as an engineering design or quotation.

## Deploy the website

The GitHub Actions workflow publishes only the `frontend/` directory. The C++ program and documentation stay out of the website bundle.

1. In GitHub, open **Settings → Pages** for this repository.
2. Under **Build and deployment**, choose **GitHub Actions** as the source.
3. Push a change to `main`, or start **Deploy GitHub Pages** from the Actions tab.
4. GitHub shows the public website address on **Settings → Pages** after the workflow succeeds.

After the one-time Pages setting is enabled, pushes to `main` publish automatically.

## Local work

There is no JavaScript package installation. The browser worksheet is plain HTML, CSS and JavaScript. The C++ command-line program is built separately with a C++17 compiler. Each part has its own README with its exact commands.
