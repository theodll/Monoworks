FROM gradle:8.14-jdk21 AS build
WORKDIR /app

COPY gradle gradle
COPY gradlew build.gradle.kts settings.gradle.kts ./
RUN ./gradlew dependencies --no-daemon

COPY src ./src
RUN ./gradlew buildFatJar --no-daemon || ./gradlew shadowJar --no-daemon || ./gradlew build --no-daemon

FROM eclipse-temurin:21-jre-alpine AS runtime
WORKDIR /app

RUN addgroup -S ktor && adduser -S ktor -G ktor \
    && mkdir -p /app/reports \
    && chown -R ktor:ktor /app

USER ktor

# Copy built fat JAR (update pattern if your artifact has a specific name)
COPY --from=build --chown=ktor:ktor /app/build/libs/*-all.jar /app/app.jar

ENV PORT=9090
EXPOSE 9090

ENTRYPOINT ["sh", "-c", "exec java -XX:+UseContainerSupport -XX:MaxRAMPercentage=75.0 -jar /app/app.jar"]