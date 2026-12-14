# ==========================================
# Stage 1: Builder (کامپایل کردن کدها)
# ==========================================
FROM ubuntu:24.04 AS builder

# جلوگیری از پرسیدن سوالات تعاملی موقع نصب
ENV DEBIAN_FRONTEND=noninteractive

# نصب پیش‌نیازهای کامپایل
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    libsqlite3-dev \
    qt6-base-dev \
    qt6-charts-dev\
    && rm -rf /var/lib/apt/lists/*

# تنظیم پوشه کاری
WORKDIR /app

# کپی کردن تمام فایل‌های پروژه به داخل کانتینر
COPY . .

# ساخت پوشه build و کامپایل پروژه (فقط Agent و Collector)
RUN mkdir -p build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release && \
    make -j$(nproc)

# ==========================================
# Stage 2: Runtime (ایمیج نهایی و سبک)
# ==========================================
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# فقط کتابخانه‌های زمان اجرا (Runtime) رو نصب می‌کنیم (نه کامپایلر)
RUN apt-get update && apt-get install -y \
    libsqlite3-0 \
    libqt6core6 \
    libqt6network6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# کپی کردن فایل‌های اجرایی کامپایل شده از مرحله قبل
COPY --from=builder /app/build/agent/agent /app/agent
COPY --from=builder /app/build/collector/collector /app/collector

# پورت‌های کالکتور رو باز می‌کنیم
EXPOSE 9000 9001

# دستور پیش‌فرض (قابل تغییر در docker-compose)
CMD ["/app/collector"]
