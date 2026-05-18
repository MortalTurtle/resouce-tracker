# ============================================
# Этап 1: сборка TypeScript
# ============================================
FROM node:20-alpine AS builder

WORKDIR /app

COPY tsconfig.json ./
RUN npm install -g typescript

COPY app.ts ./
COPY index.html styles.css ./

RUN tsc --project tsconfig.json

# ============================================
# Этап 2: веб-сервер
# ============================================
FROM nginx:alpine

COPY --from=builder /app/index.html /usr/share/nginx/html/
COPY --from=builder /app/styles.css /usr/share/nginx/html/
COPY --from=builder /app/dist/app.js /usr/share/nginx/html/

# Конфиг nginx через отдельный файл (без экранирования)
COPY nginx.conf /etc/nginx/conf.d/default.conf

EXPOSE 80

CMD ["nginx", "-g", "daemon off;"]
