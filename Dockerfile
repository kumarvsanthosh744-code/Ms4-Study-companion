FROM gcc:latest
WORKDIR /app
COPY . .
RUN gcc ms4.c -o app
EXPOSE 10000
CMD ["./app"]
