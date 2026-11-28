# Infrastructure Network Optimizer

A small planning worksheet for comparing candidate connections between infrastructure sites. Enter the sites, list possible links and their estimated costs, then calculate the lowest-cost set of links that connects them.

The project has two ways to work through the same graph problem: a browser worksheet for visual planning, and a C++ command-line program for the algorithms.

## Start here

- **Use the planner:** open [`frontend/index.html`](frontend/index.html) or follow [`frontend/README.md`](frontend/README.md).
- **Build the C++ program:** follow [`backend/cpp/README.md`](backend/cpp/README.md).
- **Understand the folders:** read [`docs/architecture.md`](docs/architecture.md).
- **Deploy the website:** follow [Deploy the website](#deploy-the-website).

## Repository map

```text
.
├── frontend/                 Browser-based planning worksheet
│   ├── index.html            Page structure and labels
│   ├── css/styles.css        Layout, colours, mobile and print styles
│   ├── js/app.js             Graph editing, algorithms and drawing
│   └── README.md             Local run instructions
├── backend/
│   └── cpp/                  Standalone C++17 command-line planner
│       ├── main.cpp
│       ├── sample-input.txt
│       └── README.md         Build steps and input format
├── docs/                     Architecture notes
├── requirements.txt          Python dependency note (no packages needed)
└── .github/workflows/        GitHub Pages publishing workflow
```

## What the planner does

- Loads two example water networks or starts with a blank worksheet.
- Lets you rename sites and edit candidate links and costs.
- Draws the candidate graph and marks the links in the least-cost plan.
- Runs Kruskal with Disjoint Set Union and checks its result with Prim.
- Reports when the supplied links cannot connect every site.
- Flags selected links whose removal disconnects the proposed plan.
- Saves the worksheet in the current browser and exports a printable text summary.

The tool assumes each supplied link is feasible and costs use the same unit. It does not model GIS distance, terrain, pressure, capacity, land access, construction quantities, lifecycle costs, or permits. Use its output to explore graph connectivity and compare draft costs, not as an engineering design or quotation.

## Deploy the website

GitHub Actions publishes only the `frontend/` directory. The C++ program and documentation are not included in the website.

1. On GitHub, open this repository and go to **Settings → Pages**.
2. Under **Build and deployment → Source**, choose **GitHub Actions**. This one-time setting is already enabled for this repository.
3. Save your changes in VS Code, then commit and push them to `main`:

   ```bash
   git add .
   git commit -m "Describe your change"
   git push origin main
   ```

4. Open the **Actions** tab and select the newest **Deploy GitHub Pages** run. Wait for both the `build` and `deploy` jobs to pass.
5. Open **Settings → Pages** and follow the published site link. The current site is [Infrastructure Network Optimizer](https://ce24b101-aniket.github.io/Infrastructure-Network-Optimizer/).

After the Pages source is set to GitHub Actions, pushes to `main` publish automatically.

## Run locally

There are no JavaScript or Python packages to install. The root [`requirements.txt`](requirements.txt) documents that the project has no Python dependencies. To preview the website from the repository root, use Python's built-in static server:

```bash
python -m http.server 8000 --directory frontend
```

Open <http://localhost:8000>. Build the C++ command-line program separately with a C++17 compiler; the build commands are in [`backend/cpp/README.md`](backend/cpp/README.md).
