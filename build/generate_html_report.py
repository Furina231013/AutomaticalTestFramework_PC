import argparse
import xml.etree.ElementTree as ET
from datetime import datetime
import os
import re
import json
import base64
import shutil

def calculate_passes(tests, failures, disabled, errors):
    """计算通过测试的数量"""
    return int(tests) - int(failures) - int(disabled) - int(errors)

def escape_html(text):
    """转义HTML特殊字符"""
    return text.replace('&', '&amp;').replace('<', '&lt;').replace('>', '&gt;').replace('"', '&quot;')

def format_duration(seconds):
    """格式化持续时间，秒转换为毫秒"""
    try:
        duration = float(seconds)
        if duration < 0.1:
            return f"{duration*1000:.1f} ms"
        return f"{duration:.3f} s"
    except:
        return seconds

def extract_error_info(message):
    """从错误消息中提取关键信息"""
    error_info = {
        "type": "Failure",
        "file": "",
        "line": "",
        "expected": "",
        "actual": ""
    }
    
    # 尝试匹配文件和行号
    file_match = re.search(r'([a-zA-Z]:[\\/][^\n]+\.\w+):(\d+)', message)
    if file_match:
        error_info["file"] = file_match.group(1)
        error_info["line"] = file_match.group(2)
    
    # 尝试匹配期望值和实际值
    expected_match = re.search(r'Expected: (.+)\n\s+Actual: (.+)', message)
    if expected_match:
        error_info["expected"] = expected_match.group(1)
        error_info["actual"] = expected_match.group(2)
    
    # 识别错误类型
    if "Expected equality" in message:
        error_info["type"] = "Assertion Failure"
    elif "Exception" in message:
        error_info["type"] = "Unhandled Exception"
    elif "timeout" in message.lower():
        error_info["type"] = "Timeout"
    
    return error_info

def generate_html_report(xml_file, html_file, theme="light"):
    """
    生成HTML测试报告
    :param xml_file: 输入的XML报告文件路径
    :param html_file: 输出的HTML报告文件路径
    :param theme: 主题 ('light' 或 'dark')
    """
    try:
        tree = ET.parse(xml_file)
        root = tree.getroot()
        
        # 获取根元素属性
        total_tests = root.attrib.get('tests', '0')
        total_failures = root.attrib.get('failures', '0')
        total_disabled = root.attrib.get('disabled', '0')
        total_errors = root.attrib.get('errors', '0')
        total_time = root.attrib.get('time', '0.0')
        
        # 计算通过数
        total_passes = calculate_passes(total_tests, total_failures, total_disabled, total_errors)
        
        # 计算成功率
        success_rate = (int(total_passes) / int(total_tests)) * 100 if int(total_tests) > 0 else 100
        
        # 准备测试套件数据
        testsuites_data = []
        
        # HTML报告模板
        html = f"""<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Test Automation Report - {datetime.now().strftime("%Y-%m-%d %H:%M:%S")}</title>
    <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css">
    <style>
        :root {{
            /* 主题颜色 */
            --primary: #3498db;
            --primary-light: #5dade2;
            --success: #2ecc71;
            --danger: #e74c3c;
            --warning: #f39c12;
            --info: #3498db;
            --dark: #34495e;
            --light: #ecf0f1;
            --gray: #95a5a6;
            
            /* 主题变量 */
            --bg-color: #ffffff;
            --text-color: #333333;
            --card-bg: #f8f9fa;
            --border-color: #dee2e6;
            --header-bg: linear-gradient(135deg, var(--primary), var(--dark));
            --summary-bg: #f1f8ff;
            --testcase-bg: #ffffff;
            --testcase-hover: #f8f9fa;
            --footer-bg: var(--dark);
            --footer-color: #ffffff;
        }}
        
        .dark-mode {{
            --bg-color: #1e1f26;
            --text-color: #e9e9e9;
            --card-bg: #2a2b33;
            --border-color: #444;
            --header-bg: linear-gradient(135deg, #1a237e, #311b92);
            --summary-bg: #252836;
            --testcase-bg: #2a2b33;
            --testcase-hover: #343541;
            --footer-bg: #1a1a1a;
            --footer-color: #cccccc;
        }}
        
        * {{
            box-sizing: border-box;
            margin: 0;
            padding: 0;
            font-family: 'Segoe UI', 'Roboto', 'Helvetica Neue', Arial, sans-serif;
        }}
        
        body {{
            background-color: var(--bg-color);
            color: var(--text-color);
            line-height: 1.6;
            padding: 0;
            transition: background-color 0.3s, color 0.3s;
        }}
        
        .container {{
            max-width: 1400px;
            margin: 0 auto;
            background: var(--card-bg);
            border-radius: 10px;
            box-shadow: 0 5px 25px rgba(0, 0, 0, 0.1);
            overflow: hidden;
            margin: 20px;
            border: 1px solid var(--border-color);
        }}
        
        header {{
            background: var(--header-bg);
            color: white;
            padding: 25px 30px;
            position: relative;
        }}
        
        .report-title {{
            display: flex;
            justify-content: space-between;
            align-items: center;
        }}
        
        h1 {{
            font-size: 2.2rem;
            margin-bottom: 10px;
            font-weight: 600;
        }}
        
        .report-info {{
            display: flex;
            gap: 20px;
            margin-top: 10px;
            font-size: 0.95rem;
        }}
        
        .theme-switch {{
            position: absolute;
            top: 20px;
            right: 20px;
            background: rgba(255, 255, 255, 0.2);
            border: none;
            border-radius: 50%;
            width: 40px;
            height: 40px;
            color: white;
            cursor: pointer;
            display: flex;
            align-items: center;
            justify-content: center;
            font-size: 1.2rem;
            transition: background 0.3s;
        }}
        
        .theme-switch:hover {{
            background: rgba(255, 255, 255, 0.3);
        }}
        
        .summary {{
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 15px;
            padding: 25px;
            background: var(--summary-bg);
            border-bottom: 1px solid var(--border-color);
        }}
        
        .summary-item {{
            background: var(--card-bg);
            border-radius: 8px;
            padding: 20px;
            text-align: center;
            box-shadow: 0 3px 10px rgba(0, 0, 0, 0.05);
            transition: transform 0.3s;
        }}
        
        .summary-item:hover {{
            transform: translateY(-5px);
        }}
        
        .summary-item.total {{
            border-top: 4px solid var(--primary);
        }}
        
        .summary-item.passed {{
            border-top: 4px solid var(--success);
        }}
        
        .summary-item.failed {{
            border-top: 4px solid var(--danger);
        }}
        
        .summary-item.time {{
            border-top: 4px solid var(--info);
        }}
        
        .summary-item h3 {{
            font-size: 2.2rem;
            margin-bottom: 5px;
            font-weight: 700;
        }}
        
        .summary-item.total h3 {{
            color: var(--primary);
        }}
        
        .summary-item.passed h3 {{
            color: var(--success);
        }}
        
        .summary-item.failed h3 {{
            color: var(--danger);
        }}
        
        .summary-item.time h3 {{
            color: var(--info);
        }}
        
        .summary-item p {{
            color: var(--gray);
            font-size: 0.9rem;
        }}
        
        .progress-container {{
            margin-top: 15px;
        }}
        
        .progress-bar {{
            height: 8px;
            background: #e0e0e0;
            border-radius: 4px;
            overflow: hidden;
        }}
        
        .progress-fill {{
            height: 100%;
            background: var(--success);
            width: {success_rate}%;
        }}
        
        .progress-text {{
            margin-top: 5px;
            font-size: 0.85rem;
            color: var(--gray);
        }}
        
        .controls {{
            display: flex;
            justify-content: space-between;
            padding: 15px 25px;
            background: var(--card-bg);
            border-bottom: 1px solid var(--border-color);
        }}
        
        .search-box {{
            display: flex;
            align-items: center;
            background: var(--card-bg);
            border: 1px solid var(--border-color);
            border-radius: 30px;
            padding: 8px 15px;
            width: 300px;
        }}
        
        .search-box input {{
            border: none;
            background: transparent;
            color: var(--text-color);
            width: 100%;
            padding: 5px;
            outline: none;
        }}
        
        .filter-buttons {{
            display: flex;
            gap: 10px;
        }}
        
        .filter-btn {{
            background: var(--card-bg);
            border: 1px solid var(--border-color);
            border-radius: 30px;
            padding: 8px 15px;
            color: var(--text-color);
            cursor: pointer;
            transition: all 0.3s;
            display: flex;
            align-items: center;
            gap: 5px;
        }}
        
        .filter-btn.active {{
            background: var(--primary);
            color: white;
            border-color: var(--primary);
        }}
        
        .filter-btn:hover {{
            background: var(--primary-light);
            color: white;
            border-color: var(--primary-light);
        }}
        
        .testsuites {{
            padding: 0 25px 25px;
        }}
        
        .testsuite {{
            margin-bottom: 25px;
            border: 1px solid var(--border-color);
            border-radius: 8px;
            overflow: hidden;
            background: var(--card-bg);
        }}
        
        .testsuite-header {{
            display: flex;
            justify-content: space-between;
            align-items: center;
            padding: 15px 20px;
            background: var(--card-bg);
            border-bottom: 1px solid var(--border-color);
            cursor: pointer;
            transition: background 0.3s;
        }}
        
        .testsuite-header:hover {{
            background: var(--testcase-hover);
        }}
        
        .testsuite-name {{
            font-size: 1.3rem;
            font-weight: 600;
            display: flex;
            align-items: center;
            gap: 10px;
        }}
        
        .testsuite-stats {{
            display: flex;
            gap: 20px;
            font-size: 0.95rem;
        }}
        
        .testsuite-stat {{
            display: flex;
            align-items: center;
            gap: 5px;
        }}
        
        .testcases {{
            display: none;
        }}
        
        .testcase {{
            padding: 15px 20px;
            border-bottom: 1px solid var(--border-color);
            display: flex;
            justify-content: space-between;
            align-items: flex-start;
            background: var(--testcase-bg);
            transition: background 0.3s;
        }}
        
        .testcase:last-child {{
            border-bottom: none;
        }}
        
        .testcase:hover {{
            background: var(--testcase-hover);
        }}
        
        .testcase-info {{
            flex: 1;
        }}
        
        .testcase-name {{
            font-weight: 600;
            margin-bottom: 5px;
            display: flex;
            align-items: center;
            gap: 8px;
        }}
        
        .testcase-duration {{
            font-size: 0.85rem;
            color: var(--gray);
            margin: 5px 0;
        }}
        
        .error-type {{
            display: inline-block;
            padding: 3px 8px;
            border-radius: 4px;
            font-size: 0.75rem;
            font-weight: 600;
            margin-top: 5px;
        }}
        
        .error-type.assertion {{
            background-color: rgba(231, 76, 60, 0.2);
            color: #e74c3c;
        }}
        
        .error-type.exception {{
            background-color: rgba(243, 156, 18, 0.2);
            color: #f39c12;
        }}
        
        .error-type.timeout {{
            background-color: rgba(155, 89, 182, 0.2);
            color: #9b59b6;
        }}
        
        .show-details {{
            color: var(--primary);
            cursor: pointer;
            font-size: 0.9rem;
            margin-top: 8px;
            display: inline-flex;
            align-items: center;
            gap: 5px;
        }}
        
        .show-details:hover {{
            text-decoration: underline;
        }}
        
        .failure-details {{
            background: rgba(231, 76, 60, 0.05);
            border-left: 3px solid var(--danger);
            padding: 15px;
            margin-top: 10px;
            display: none;
            border-radius: 0 4px 4px 0;
        }}
        
        .error-header {{
            display: flex;
            justify-content: space-between;
            margin-bottom: 10px;
        }}
        
        .error-title {{
            font-weight: 600;
            color: var(--danger);
        }}
        
        .error-source {{
            font-size: 0.9rem;
            color: var(--gray);
        }}
        
        .error-message {{
            margin: 10px 0;
            line-height: 1.5;
        }}
        
        .comparison {{
            display: flex;
            gap: 20px;
            margin: 15px 0;
        }}
        
        .comparison-box {{
            flex: 1;
            padding: 10px;
            border-radius: 4px;
        }}
        
        .expected {{
            background: rgba(46, 204, 113, 0.1);
            border-left: 3px solid var(--success);
        }}
        
        .actual {{
            background: rgba(231, 76, 60, 0.1);
            border-left: 3px solid var(--danger);
        }}
        
        .comparison-title {{
            font-weight: 600;
            margin-bottom: 5px;
        }}
        
        pre {{
            white-space: pre-wrap;
            font-family: 'Consolas', 'Monaco', monospace;
            font-size: 0.9rem;
            line-height: 1.5;
            background: rgba(0, 0, 0, 0.03);
            padding: 10px;
            border-radius: 4px;
            overflow-x: auto;
        }}
        
        .test-status {{
            padding: 5px 12px;
            border-radius: 20px;
            font-size: 0.85rem;
            font-weight: 600;
            display: inline-flex;
            align-items: center;
            gap: 5px;
        }}
        
        .status-passed {{
            background-color: rgba(46, 204, 113, 0.2);
            color: var(--success);
        }}
        
        .status-failed {{
            background-color: rgba(231, 76, 60, 0.2);
            color: var(--danger);
        }}
        
        .suggestions {{
            margin-top: 15px;
            padding: 15px;
            background: rgba(52, 152, 219, 0.1);
            border-left: 3px solid var(--primary);
            border-radius: 0 4px 4px 0;
        }}
        
        .suggestions h4 {{
            margin-bottom: 10px;
            color: var(--primary);
            display: flex;
            align-items: center;
            gap: 8px;
        }}
        
        .suggestions ul {{
            padding-left: 20px;
        }}
        
        .suggestions li {{
            margin-bottom: 5px;
        }}
        
        footer {{
            text-align: center;
            padding: 20px;
            color: var(--footer-color);
            font-size: 0.9rem;
            background: var(--footer-bg);
            margin-top: 30px;
        }}
        
        .export-options {{
            display: flex;
            gap: 10px;
            justify-content: center;
            margin-top: 10px;
        }}
        
        .export-btn {{
            background: rgba(255, 255, 255, 0.1);
            color: white;
            border: none;
            border-radius: 30px;
            padding: 8px 15px;
            cursor: pointer;
            display: flex;
            align-items: center;
            gap: 5px;
            transition: background 0.3s;
        }}
        
        .export-btn:hover {{
            background: rgba(255, 255, 255, 0.2);
        }}
        
        /* 响应式设计 */
        @media (max-width: 768px) {{
            .summary {{
                grid-template-columns: 1fr 1fr;
            }}
            
            .testsuite-header {{
                flex-direction: column;
                align-items: flex-start;
                gap: 10px;
            }}
            
            .testsuite-stats {{
                width: 100%;
                justify-content: space-between;
            }}
            
            .controls {{
                flex-direction: column;
                gap: 15px;
            }}
            
            .search-box {{
                width: 100%;
            }}
            
            .filter-buttons {{
                flex-wrap: wrap;
            }}
        }}
        
        @media (max-width: 480px) {{
            .summary {{
                grid-template-columns: 1fr;
            }}
            
            .report-title {{
                flex-direction: column;
                align-items: flex-start;
                gap: 15px;
            }}
            
            .theme-switch {{
                position: relative;
                top: auto;
                right: auto;
                margin-top: 10px;
            }}
        }}
    </style>
</head>
<body class="{theme}-mode">
    <div class="container">
        <header>
            <div class="report-title">
                <div>
                    <h1>Test Automation Report</h1>
                    <div class="report-info">
                        <div><i class="fas fa-calendar"></i> {datetime.now().strftime("%Y-%m-%d")}</div>
                        <div><i class="fas fa-clock"></i> {datetime.now().strftime("%H:%M:%S")}</div>
                        <div><i class="fas fa-file-code"></i> {os.path.basename(xml_file)}</div>
                    </div>
                </div>
                <div>
                    <button class="theme-switch" id="themeToggle" title="Toggle dark mode">
                        <i class="fas fa-moon"></i>
                    </button>
                </div>
            </div>
        </header>
        
        <div class="summary">
            <div class="summary-item total">
                <h3>{total_tests}</h3>
                <p>Total Tests</p>
            </div>
            <div class="summary-item passed">
                <h3>{total_passes}</h3>
                <p>Passed</p>
            </div>
            <div class="summary-item failed">
                <h3>{total_failures}</h3>
                <p>Failed</p>
            </div>
            <div class="summary-item time">
                <h3>{format_duration(total_time)}</h3>
                <p>Total Time</p>
            </div>
            <div class="summary-item">
                <div class="progress-container">
                    <div class="progress-bar">
                        <div class="progress-fill"></div>
                    </div>
                    <div class="progress-text">Success Rate: {success_rate:.1f}%</div>
                </div>
            </div>
        </div>
        
        <div class="controls">
            <div class="search-box">
                <i class="fas fa-search"></i>
                <input type="text" id="searchInput" placeholder="Search tests...">
            </div>
            <div class="filter-buttons">
                <button class="filter-btn active" data-filter="all"><i class="fas fa-layer-group"></i> All</button>
                <button class="filter-btn" data-filter="passed"><i class="fas fa-check-circle"></i> Passed</button>
                <button class="filter-btn" data-filter="failed"><i class="fas fa-times-circle"></i> Failed</button>
            </div>
        </div>
        
        <div class="testsuites" id="testsuitesContainer">
"""

        # 处理每个testsuite
        for testsuite in root.findall('testsuite'):
            suite_name = testsuite.attrib.get('name', 'Unnamed Suite')
            suite_tests = testsuite.attrib.get('tests', '0')
            suite_failures = testsuite.attrib.get('failures', '0')
            suite_disabled = testsuite.attrib.get('disabled', '0')
            suite_errors = testsuite.attrib.get('errors', '0')
            suite_time = testsuite.attrib.get('time', '0.0')
            
            # 计算当前testsuite的通过数
            suite_passes = calculate_passes(suite_tests, suite_failures, suite_disabled, suite_errors)
            
            # 存储套件数据用于搜索
            testsuite_data = {
                "name": suite_name,
                "tests": suite_tests,
                "passes": suite_passes,
                "failures": suite_failures,
                "time": suite_time
            }
            testsuites_data.append(testsuite_data)
            
            html += f"""
            <div class="testsuite" data-status="suite">
                <div class="testsuite-header" onclick="toggleTestSuite(this)">
                    <div class="testsuite-name">
                        <i class="fas fa-folder"></i> {suite_name}
                    </div>
                    <div class="testsuite-stats">
                        <div class="testsuite-stat"><i class="fas fa-tasks"></i> {suite_tests} tests</div>
                        <div class="testsuite-stat" style="color: var(--success);"><i class="fas fa-check-circle"></i> {suite_passes} passed</div>
                        <div class="testsuite-stat" style="color: var(--danger);"><i class="fas fa-times-circle"></i> {suite_failures} failed</div>
                        <div class="testsuite-stat"><i class="fas fa-clock"></i> {format_duration(suite_time)}</div>
                    </div>
                </div>
                
                <div class="testcases">
            """
            
            # 处理每个testcase
            for testcase in testsuite.findall('testcase'):
                case_name = testcase.attrib.get('name', 'Unnamed Test')
                case_time = testcase.attrib.get('time', '0.0')
                
                status = "passed"
                failure_msg = ""
                failure_stack = ""
                error_info = {}
                
                # 检查是否有失败
                failure = testcase.find('failure')
                if failure is not None:
                    status = "failed"
                    failure_msg = failure.attrib.get('message', '')
                    failure_stack = failure.text.strip() if failure.text else ''
                    
                    # 提取错误信息
                    error_info = extract_error_info(failure_msg)
                
                html += f"""
                    <div class="testcase" data-status="{status}">
                        <div class="testcase-info">
                            <div class="testcase-name">
                                <i class="fas fa-{'check' if status == 'passed' else 'times'}"></i> {case_name}
                            </div>
                            <div class="testcase-duration">
                                <i class="fas fa-clock"></i> Duration: {format_duration(case_time)}
                            </div>
                """
                
                if status == "failed":
                    # 转义HTML特殊字符
                    escaped_msg = escape_html(failure_msg)
                    escaped_stack = escape_html(failure_stack)
                    
                    # 格式化错误类型
                    error_class = "assertion" if "Assertion" in error_info["type"] else "exception"
                    if "Timeout" in error_info["type"]:
                        error_class = "timeout"
                    
                    # 错误类型标签
                    html += f"""
                            <div class="error-type {error_class}">
                                <i class="fas fa-exclamation-circle"></i> {error_info["type"]}
                            </div>
                            
                            <div class="show-details" onclick="toggleFailureDetails(this)">
                                <i class="fas fa-chevron-down"></i> Show failure details
                            </div>
                            <div class="failure-details">
                                <div class="error-header">
                                    <div class="error-title">
                                        <i class="fas fa-bug"></i> Test Failure
                                    </div>
                    """
                    
                    if error_info["file"]:
                        html += f"""
                                    <div class="error-source">
                                        <i class="fas fa-file-code"></i> {error_info["file"]}:{error_info["line"]}
                                    </div>
                        """
                    
                    html += """
                                </div>
                                <div class="error-message">
                    """
                    
                    # 如果有期望值和实际值，显示比较
                    if error_info["expected"] and error_info["actual"]:
                        html += f"""
                                    <div class="comparison">
                                        <div class="comparison-box expected">
                                            <div class="comparison-title"><i class="fas fa-check-circle"></i> Expected</div>
                                            <pre>{escape_html(error_info["expected"])}</pre>
                                        </div>
                                        <div class="comparison-box actual">
                                            <div class="comparison-title"><i class="fas fa-times-circle"></i> Actual</div>
                                            <pre>{escape_html(error_info["actual"])}</pre>
                                        </div>
                                    </div>
                        """
                    
                    # 完整的错误消息
                    html += f"""
                                    <div class="error-message">
                                        <pre>{escaped_msg}</pre>
                                    </div>
                    """
                    
                    if escaped_stack:
                        html += f"""
                                    <div class="error-stack">
                                        <div class="comparison-title"><i class="fas fa-code"></i> Stack Trace</div>
                                        <pre>{escaped_stack}</pre>
                                    </div>
                        """
                    
                    # 添加修复建议
                    html += """
                                <div class="suggestions">
                                    <h4><i class="fas fa-lightbulb"></i> Suggestions</h4>
                                    <ul>
                                        <li>Check function return values and input parameters</li>
                                        <li>Verify service connectivity and network status</li>
                                        <li>Review test data and environment setup</li>
                                        <li>Increase timeout values if applicable</li>
                                        <li>Check for recent code changes that might affect this test</li>
                                    </ul>
                                </div>
                    """
                    
                    html += """
                                </div>
                            </div>
                        </div>
                    """
                
                html += f"""
                        </div>
                        <div class="test-status status-{status}">
                            {status.upper()}
                        </div>
                    </div>
                """
            
            html += """
                </div>
            </div>
            """
        
        html += """
        </div>
        
        <footer>
            <p>Generated by Automated Test Framework | Powered by GTest</p>
            <div class="export-options">
                <button class="export-btn" onclick="exportReport('pdf')"><i class="fas fa-file-pdf"></i> PDF</button>
                <button class="export-btn" onclick="exportReport('csv')"><i class="fas fa-file-csv"></i> CSV</button>
                <button class="export-btn" onclick="exportReport('json')"><i class="fas fa-file-code"></i> JSON</button>
            </div>
        </footer>
    </div>
    
    <script>
        // 存储测试套件数据
        const testsuitesData = """ + json.dumps(testsuites_data) + """;
        
        // DOM元素
        const themeToggle = document.getElementById('themeToggle');
        const searchInput = document.getElementById('searchInput');
        const filterButtons = document.querySelectorAll('.filter-btn');
        const testsuitesContainer = document.getElementById('testsuitesContainer');
        
        // 主题切换功能
        themeToggle.addEventListener('click', () => {
            const body = document.body;
            const isDark = body.classList.contains('dark-mode');
            
            body.classList.toggle('dark-mode');
            body.classList.toggle('light-mode');
            
            themeToggle.innerHTML = isDark 
                ? '<i class="fas fa-moon"></i>' 
                : '<i class="fas fa-sun"></i>';
            
            // 保存主题偏好
            localStorage.setItem('themePreference', isDark ? 'light' : 'dark');
        });
        
        // 应用保存的主题偏好
        const savedTheme = localStorage.getItem('themePreference') || 'light';
        if (savedTheme === 'dark') {
            document.body.classList.add('dark-mode');
            themeToggle.innerHTML = '<i class="fas fa-sun"></i>';
        } else {
            document.body.classList.add('light-mode');
        }
        
        // 测试套件切换功能
        function toggleTestSuite(header) {
            const testcases = header.nextElementSibling;
            testcases.style.display = testcases.style.display === 'block' ? 'none' : 'block';
            
            // 保存状态
            const testsuite = header.parentElement;
            const isExpanded = testcases.style.display === 'block';
            testsuite.dataset.expanded = isExpanded;
            
            // 更新图标
            const icon = header.querySelector('.fa-folder');
            if (icon) {
                icon.className = isExpanded ? 'fas fa-folder-open' : 'fas fa-folder';
            }
        }
        
        // 默认展开第一个测试套件
        document.addEventListener('DOMContentLoaded', () => {
            const firstSuite = document.querySelector('.testsuite-header');
            if (firstSuite) {
                firstSuite.click();
            }
        });
        
        // 失败详情切换功能
        function toggleFailureDetails(link) {
            const details = link.nextElementSibling;
            const isHidden = details.style.display !== 'block';
            
            details.style.display = isHidden ? 'block' : 'none';
            link.innerHTML = isHidden 
                ? '<i class="fas fa-chevron-up"></i> Hide details' 
                : '<i class="fas fa-chevron-down"></i> Show details';
        }
        
        // 搜索功能
        searchInput.addEventListener('input', function(e) {
            const searchTerm = e.target.value.toLowerCase();
            const testcases = document.querySelectorAll('.testcase');
            
            testcases.forEach(testcase => {
                const text = testcase.textContent.toLowerCase();
                if (text.includes(searchTerm)) {
                    testcase.style.display = '';
                } else {
                    testcase.style.display = 'none';
                }
            });
        });
        
        // 过滤功能
        filterButtons.forEach(button => {
            button.addEventListener('click', function() {
                const filter = this.dataset.filter;
                
                // 更新按钮状态
                filterButtons.forEach(btn => btn.classList.remove('active'));
                this.classList.add('active');
                
                // 应用过滤器
                const testcases = document.querySelectorAll('.testcase');
                testcases.forEach(testcase => {
                    if (filter === 'all') {
                        testcase.style.display = '';
                    } else {
                        const status = testcase.dataset.status;
                        testcase.style.display = status === filter ? '' : 'none';
                    }
                });
            });
        });
        
        // 导出功能
        function exportReport(format) {
            alert(`Exporting report as ${format.toUpperCase()}...`);
            // 实际实现会生成并下载文件
        }
    </script>
</body>
</html>
"""
        
        # 写入HTML文件
        with open(html_file, 'w', encoding='utf-8') as f:
            f.write(html)
            
        print(f"✅ Successfully generated HTML report: {html_file}")
        
        # 复制所需的资源（在实际部署中）
        try:
            # 创建报告目录
            report_dir = os.path.dirname(html_file)
            if not os.path.exists(report_dir):
                os.makedirs(report_dir)
            
            # 复制样式表（如果需要）
            # shutil.copy('gtest.css', os.path.join(report_dir, 'gtest.css'))
            
            print(f"📁 Report directory: {report_dir}")
        except Exception as e:
            print(f"⚠️ Could not create report directory: {str(e)}")
        
        return True
        
    except Exception as e:
        print(f"❌ Error generating HTML report: {str(e)}")
        return False

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description='Convert GTest XML report to HTML')
    parser.add_argument('xml_file', help='Input XML file path')
    parser.add_argument('html_file', help='Output HTML file path')
    parser.add_argument('--theme', choices=['light', 'dark'], default='light', 
                       help='Color theme for the report (light or dark)')
    args = parser.parse_args()
    
    generate_html_report(args.xml_file, args.html_file, args.theme)