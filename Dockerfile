FROM gcc:latest
WORKDIR /app
COPY . .
RUN gcc main.c -o app
EXPOSE 10000
CMD ["./app"]
