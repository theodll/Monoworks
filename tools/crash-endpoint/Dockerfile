
FROM eclipse-temurin:27-jdk AS build
# ---------- Stage 1: Build ----------
WORKDIR /src

# Der kotlin-Wrapper laedt Toolchain und JRE selbst herunter
RUN apt-get update \
    && apt-get install -y --no-install-recommends curl unzip \
    && rm -rf /var/lib/apt/lists/*

COPY . .

# CRLF -> LF (falls die Datei unter Windows ausgecheckt wurde), dann ausfuehrbares JAR bauen
RUN set -eux; \
    sed -i 's/\r$//' kotlin; \
    chmod +x kotlin; \
    ./kotlin package; \
    cp "$(find build -name '*-executable.jar' -print -quit)" /app.jar

# ---------- Stage 2: Runtime ----------
FROM eclipse-temurin:21-jre
WORKDIR /app

# Nicht als root laufen; /app/reports gehoert dem App-User,
# damit das Named Volume "reports_data" beim ersten Mount beschreibbar ist
RUN groupadd --system app \
    && useradd --system --gid app --home-dir /app app \
    && mkdir -p /app/reports \
    && chown -R app:app /app

COPY --from=build --chown=app:app /app.jar /app/app.jar

USER app

# Passt zu PORT / KTOR_DEPLOYMENT_PORT und "9090:9090" in der compose.yaml
EXPOSE 9090

ENTRYPOINT ["java", "-XX:MaxRAMPercentage=75", "-jar", "/app/app.jar"]