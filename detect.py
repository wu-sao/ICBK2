import cv2
import numpy as np

img_names = ["img1.jpg", "img2.jpg", "img3.jpg", "img4.jpg", "img5.jpg"]

# 绿色小球 HSV 范围
LOWER_GREEN = np.array([20, 30, 30])
UPPER_GREEN = np.array([90, 255, 255])

# 霍夫圆参数
HOUGH_PARAM2 = 26       # 越大越严格，假圆越少
MIN_RADIUS = 10
MAX_RADIUS = 50
MIN_DIST = 18            # 圆心之间最小距离，避免同一球重复出圆

# 重叠抑制：两个圆心距离小于此值时视为同一个球，只保留一个
CENTER_DIST_THRESHOLD = 16


def detect_green_balls(img):
    hsv = cv2.cvtColor(img, cv2.COLOR_BGR2HSV)
    gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)
    gray = cv2.medianBlur(gray, 5)

    circles = cv2.HoughCircles(
        gray,
        cv2.HOUGH_GRADIENT,
        dp=1.2,
        minDist=MIN_DIST,
        param1=50,
        param2=HOUGH_PARAM2,
        minRadius=MIN_RADIUS,
        maxRadius=MAX_RADIUS,
    )

    count = 0
    kept = []

    if circles is not None:
        circles = np.uint16(np.around(circles))

        for i in circles[0, :]:
            cx, cy, r = int(i[0]), int(i[1]), int(i[2])

            if cy >= img.shape[0] or cx >= img.shape[1]:
                continue

            # 颜色校验：必须是绿色小球，排除白球/电线/设备
            h, s, v = hsv[cy, cx]
            if not (LOWER_GREEN[0] < h < UPPER_GREEN[0] and
                    LOWER_GREEN[1] < s < UPPER_GREEN[1] and
                    LOWER_GREEN[2] < v < UPPER_GREEN[2]):
                continue

            # 重叠抑制：和已保留圆心太近则跳过
            too_close = False
            for (kx, ky, kr) in kept:
                dist = np.hypot(cx - kx, cy - ky)
                if dist < CENTER_DIST_THRESHOLD:
                    too_close = True
                    break

            if too_close:
                continue

            kept.append((cx, cy, r))
            cv2.circle(img, (cx, cy), r, (0, 0, 255), 2)
            count += 1

    return count


for name in img_names:
    img = cv2.imread(name)
    if img is None:
        print(f"{name} 读取失败，请确认文件存在！")
        continue

    img_copy = img.copy()
    count = detect_green_balls(img_copy)

    print(f"{name} 检测到小球数量：{count}")

    result_img = np.hstack([img, img_copy])
    out_name = "result_" + name
    cv2.imwrite(out_name, result_img)
    print(f"已保存输出图片：{out_name}")

