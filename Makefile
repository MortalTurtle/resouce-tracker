BACKEND_DIR    = backend
BACKEND_TARGET = resource-tracker

FRONTEND_DIR   = frontend
PORT           = 80
IMAGE          = resource-tracker-frontend
CONTAINER      = tracker-frontend

.PHONY: all
all: backend frontend

.PHONY: run
run: serve-backend serve-frontend

.PHONY: docker-run
docker-run: serve-backend frontend-docker-run

.PHONY: stop-backend
stop-backend:
	@echo "Stopping backend..."
	-pkill -f "$(BACKEND_TARGET)"
	@echo "Backend stopped"

.PHONY: stop-frontend
stop-frontend:
	@echo "Stopping frontend server..."
	-pkill -f "python3 -m http.server $(PORT)" 2>/dev/null || true
	@echo "Frontend server stopped"

.PHONY: stop
stop: stop-backend stop-frontend

.PHONY: docker-stop
docker-stop: stop-backend frontend-docker-stop

.PHONY: backend
backend:
	$(MAKE) -C $(BACKEND_DIR)

.PHONY: backend-clean
backend-clean:
	$(MAKE) -C $(BACKEND_DIR) clean TARGET="$(BACKEND_TARGET)"

.PHONY: serve-backend
serve-backend: backend
	cd $(BACKEND_DIR) && ./$(BACKEND_TARGET) &

.PHONY: install
install:
	$(MAKE) -C $(FRONTEND_DIR) install

.PHONY: frontend
frontend: install
	$(MAKE) -C $(FRONTEND_DIR) build

.PHONY: frontend-clean
frontend-clean:
	$(MAKE) -C $(FRONTEND_DIR) clean

.PHONY: serve-frontend
serve-frontend: frontend
	$(MAKE) -C $(FRONTEND_DIR) serve PORT=$(PORT)

.PHONY: frontend-docker-build
frontend-docker-build:
	$(MAKE) -C $(FRONTEND_DIR) docker-build IMAGE=$(IMAGE)

.PHONY: frontend-docker-run
frontend-docker-run: frontend-docker-build
	$(MAKE) -C $(FRONTEND_DIR) docker-run \
		IMAGE=$(IMAGE) \
		CONTAINER=$(CONTAINER) \
		PORT=$(PORT)

.PHONY: frontend-docker-stop
frontend-docker-stop:
	$(MAKE) -C $(FRONTEND_DIR) docker-stop CONTAINER=$(CONTAINER)

.PHONY: frontend-docker-logs
frontend-docker-logs:
	$(MAKE) -C $(FRONTEND_DIR) docker-logs CONTAINER=$(CONTAINER)

.PHONY: frontend-docker-clean
frontend-docker-clean:
	$(MAKE) -C $(FRONTEND_DIR) docker-clean \
		IMAGE=$(IMAGE) \
		CONTAINER=$(CONTAINER)

.PHONY: clean
clean: backend-clean frontend-clean

.PHONY: docker-clean
docker-clean: backend-clean frontend-docker-clean

.PHONY: info
info:
	@echo "Backend directory  : $(BACKEND_DIR)"
	@echo "Frontend directory : $(FRONTEND_DIR)"
	@echo ""
	@echo "Build:"
	@echo "  make all              - Build both backend and frontend"
	@echo "  make backend          - Build backend only"
	@echo "  make frontend         - Build frontend only"
	@echo ""
	@echo "Run locally:"
	@echo "  make run              - Run all"
	@echo "  make serve-backend    - Backend only"
	@echo "  make serve-frontend   - Frontend only"
	@echo ""
	@echo "Run with Docker:"
	@echo "  make docker-run       - Run backend locally + frontend in Docker"
	@echo "  make frontend-docker-run     - Run frontend only"
	@echo ""
	@echo "Stop:"
	@echo "  make stop             - Stop local backend + frontend"
	@echo "  make stop-backend     - Stop local backend"
	@echo "  make stop-frontend    - Stop local frontend"
	@echo "  make docker-stop      - Stop frontend Docker container + local backend"
	@echo "  make frontend-docker-stop    - Stop frontend Docker container"
	@echo ""
	@echo "Clean:"
	@echo "  make clean            - Clean all build artifacts"
	@echo "  make backend-clean    - Clean backend"
	@echo "  make frontend-clean   - Clean frontend"
	@echo "  make docker-clean     - Clean backend + Docker image/container"
	@echo ""
	@echo "Other:"
	@echo "  make install              - Install frontend dependencies"
	@echo "  make frontend-docker-logs - View frontend Docker logs"
