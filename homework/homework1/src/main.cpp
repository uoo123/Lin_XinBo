#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

using namespace cv;
using namespace std;

int main() {
    cout << "=== OpenCV C++ Hello World 程序 ===" << endl;
    cout << "OpenCV 版本: " << CV_VERSION << endl;
    
    Mat image;
    bool imageLoaded = false;
    
    // 1. 尝试读取图片文件
    cout << "\n1. 尝试加载图像文件..." << endl;
    try {
        image = imread("image.jpg");
        if (!image.empty()) {
            cout << "✓ 成功加载 image.jpg" << endl;
            cout << "  图像尺寸: " << image.cols << " x " << image.rows << endl;
            cout << "  通道数: " << image.channels() << endl;
            imageLoaded = true;
        } else {
            cout << "✗ 未找到 image.jpg 或文件损坏" << endl;
        }
    }
    catch (const cv::Exception& e) {
        cout << "✗ 加载图像时发生异常: " << e.what() << endl;
    }
    catch (...) {
        cout << "✗ 加载图像时发生未知异常" << endl;
    }
    
    // 2. 如果图片加载失败，创建示例图像
    if (!imageLoaded) {
        cout << "\n2. 创建示例图像..." << endl;
        try {
            // 创建蓝色背景图像
            image = Mat(400, 600, CV_8UC3, Scalar(220, 180, 60));
            
            // 添加标题
            putText(image, "OpenCV C++ Hello World", Point(80, 80),
                    FONT_HERSHEY_DUPLEX, 1.3, Scalar(255, 255, 255), 3);
            
            // 添加状态信息
            putText(image, "Generated Image - No file needed", Point(100, 140),
                    FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255, 255, 255), 2);
            
            // 添加操作说明
            putText(image, "Press any key to continue", Point(150, 250),
                    FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 0, 0), 2);
                    
            putText(image, "ESC: Exit  |  S: Save Image", Point(160, 300),
                    FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 0, 0), 1);
            
            putText(image, "This program always works!", Point(150, 350),
                    FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 100, 255), 2);
                    
            cout << "✓ 示例图像创建成功" << endl;
            cout << "  图像尺寸: 600 x 400" << endl;
        }
        catch (const cv::Exception& e) {
            cout << "✗ 严重错误: 无法创建图像 - " << e.what() << endl;
            cout << "程序无法继续，按回车键退出..." << endl;
            cin.get();
            return -1;
        }
    } else {
        // 在加载的图片上添加文字
        cout << "\n2. 在加载的图像上添加文字..." << endl;
        try {
            putText(image, "Hello OpenCV!", Point(20, 50),
                    FONT_HERSHEY_SIMPLEX, 1.2, Scalar(0, 255, 0), 3);
            putText(image, "C++ Version", Point(30, 90),
                    FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 255, 0), 2);
            cout << "✓ 文字添加成功" << endl;
        }
        catch (...) {
            cout << "⚠ 警告: 无法在图像上添加文字" << endl;
        }
    }
    
    // 3. 创建显示窗口
    cout << "\n3. 创建显示窗口..." << endl;
    try {
        namedWindow("OpenCV Hello World - C++", WINDOW_AUTOSIZE);
        cout << "✓ 窗口创建成功" << endl;
    }
    catch (const cv::Exception& e) {
        cout << "✗ 错误: 无法创建窗口 - " << e.what() << endl;
        cout << "程序无法继续，按回车键退出..." << endl;
        cin.get();
        return -1;
    }
    
    // 4. 显示图像
    cout << "\n4. 显示图像..." << endl;
    try {
        imshow("OpenCV Hello World - C++", image);
        cout << "✓ 图像显示成功" << endl;
    }
    catch (const cv::Exception& e) {
        cout << "✗ 错误: 无法显示图像 - " << e.what() << endl;
        cout << "程序无法继续，按回车键退出..." << endl;
        cin.get();
        return -1;
    }
    
    // 5. 保存输出图像（可选）
    cout << "\n5. 保存输出图像..." << endl;
    try {
        if (imwrite("output.jpg", image)) {
            cout << "✓ 图像已保存为 output.jpg" << endl;
        } else {
            cout << "⚠ 警告: 无法保存图像到 output.jpg" << endl;
        }
    }
    catch (...) {
        cout << "⚠ 警告: 保存图像时发生异常" << endl;
    }
    
    // 6. 等待用户按键
    cout << "\n" << string(50, '=') << endl;
    cout << "程序运行成功！" << endl;
    cout << "窗口已显示，请查看..." << endl;
    cout << "操作说明:" << endl;
    cout << "  - 按 ESC 键退出程序" << endl;
    cout << "  - 按 'S' 键保存图像副本" << endl;
    cout << "  - 按其他任意键退出" << endl;
    cout << string(50, '=') << endl;
    
    int key = waitKey(0);
    
    // 7. 处理按键
    if (key == 27) { // ESC 键
        cout << "\nESC 键被按下，退出程序" << endl;
    } else if (key == 's' || key == 'S') {
        cout << "\n'S' 键被按下，保存图像副本..." << endl;
        try {
            if (imwrite("saved_copy.jpg", image)) {
                cout << "✓ 图像副本已保存为 saved_copy.jpg" << endl;
            } else {
                cout << "✗ 错误: 无法保存图像副本" << endl;
            }
        }
        catch (...) {
            cout << "✗ 错误: 保存图像副本时发生异常" << endl;
        }
    } else {
        cout << "\n按键代码: " << key << "，退出程序" << endl;
    }
    
    // 8. 清理资源
    cout << "\n8. 清理资源..." << endl;
    try {
        destroyAllWindows();
        cout << "✓ 资源清理完成" << endl;
    }
    catch (...) {
        cout << "⚠ 警告: 清理资源时发生异常" << endl;
    }
    
    cout << "\n=== 程序正常结束 ===" << endl;
    cout << "感谢使用 OpenCV Hello World 程序！" << endl;
    
    return 0;
}
