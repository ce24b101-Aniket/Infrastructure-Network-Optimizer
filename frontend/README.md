# Browser worksheet

This folder is the complete static website. Start from `index.html`; the page loads its stylesheet from `css/` and behavior from `js/`.

## Run locally

From the repository root, run:

```bash
python -m http.server 8000 --directory frontend
```

Then open <http://localhost:8000>. Python serves the files; it is not an application backend. You can also open `index.html` directly, but a local server matches the deployed setup more closely.

## Where to change things

- Page text and input fields: `index.html`
- Colors, spacing, mobile layout and print layout: `css/styles.css`
- Sample networks, editing, Kruskal, Prim, drawing and export: `js/app.js`

The browser stores one working worksheet in local storage. It is not shared between people or devices and does not require an account.
