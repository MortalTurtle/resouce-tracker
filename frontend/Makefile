PORT = 80
IMAGE = resource-tracker-frontend
CONTAINER = tracker-frontend

.PHONY: install
install:
	npm install typescript

.PHONY: build
build: install
	npx tsc --project tsconfig.json
	cp index.html dist/
	cp styles.css dist/

.PHONY: serve
serve: build
	cd dist && python3 -m http.server $(PORT)
	@echo "Main page on http://localhost:$(PORT)"

.PHONY: clean
clean:
	rm -rf dist node_modules package.json package-lock.json *.js *.js.map

.PHONY: docker-build
docker-build:
	docker build -t $(IMAGE) .

.PHONY: docker-run
docker-run: docker-build
	docker run -d --name $(CONTAINER) \
		-p $(PORT):80 \
		--add-host=host.docker.internal:host-gateway \
		$(IMAGE)
	@echo "Main page on http://localhost:$(PORT)"

.PHONY: docker-stop
docker-stop:
	docker stop $(CONTAINER) 2>/dev/null || true
	docker rm $(CONTAINER) 2>/dev/null || true

.PHONY: docker-logs
docker-logs:
	docker logs -f $(CONTAINER)

.PHONY: docker-clean
docker-clean: docker-stop
	docker rmi $(IMAGE) 2>/dev/null || true
