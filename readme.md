# Resource Tracker
System resources tracker (CPU, memory) with web-interface.

## Structure
resource_tracker/
├── backend/
│ ├── src/
│ │ ├── .clangd
│ │ └── Makefile
│ ├── main.cpp
│ └── app.hpp
├── frontend/
│ ├── Dockerfile
│ ├── Makefile
│ ├── app.ts
│ ├── index.html
│ ├── nginx.conf
│ ├── styles.css
│ └── tsconfig.json
├── Makefile
├── openapi.yaml
└── readme.md

## Requirments
- Backend: g++ (C++20)
- Frontend: Node.js, npm, TypeScript
- Docker (*recommended*)

## Quick Start
```bash
make run        # Run all locally (backend + frontend) (*!!!Requires sudo if frontend on port 80*)
make docker-run # Backend locally + frontend in Docker
```
Open http://localhost for web-interface or http://localhost:8081/api/v1/metrics for api access directly, json.

## Makefile
### Info
```bash
make info       # Commands info
```
### Build
```bash
make all        # Build backend and frontend
make backend    # Backend only
make frontend   # Frontend only
make install    # Frontend dependencies locally
```
### Run
```bash
make run            # Run locally (*!!!Requires sudo if frontend on port 80*)
make serve-backend  # Backend only (default port: 8081)
make serve-frontend # Frontend only (default port: 80)
make docker-run     # Backend locally + frontend in Docker (*Recommended*)
```
### Stop
```bash
make stop           # Stop all locally
make stop-backend   # Backend only
make stop-frontend  # Frontend only
make docker-stop    # Stop local backend + frontend in Docker
```
### Clean
```bash
make clean          # Clean when built locally
make docker-clean   # Clean backend + Docker image/container
```
### Docker
```bash
make frontend-docker-build # Build image
make frontend-docker-run   # Run container
make frontend-docker-stop  # Stop container
make frontend-docker-logs  # Container logs
```
