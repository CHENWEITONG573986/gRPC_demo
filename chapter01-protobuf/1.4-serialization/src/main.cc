/**
 * @file main.cc
 * @brief 第 1.4 节：演示 protobuf 消息的序列化与反序列化。
 *
 * 本示例构建一个 Person 消息，依次演示:
 *   1. 使用各类字段（标量、枚举、嵌套、repeated、map、oneof）填充消息；
 *   2. 将消息序列化为二进制字节流（SerializeToString）；
 *   3. 与 JSON 文本对比体积，直观感受 protobuf 的紧凑性；
 *   4. 从字节流反序列化回消息（ParseFromString）并校验字段。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <google/protobuf/util/json_util.h>

#include <cstdint>
#include <iostream>
#include <string>

#include "person.pb.h"

namespace {

/**
 * @brief 构建并填充一个 Person 消息，演示各类字段的赋值方式。
 *
 * @return 填充完成的 Person 消息。
 */
demo::Person BuildPerson() {
  demo::Person person;

  // ---- 标量字段 ----
  person.set_name("Alice");   ///< 字符串字段
  person.set_age(30);         ///< 整数字段

  // ---- 枚举字段 ----
  person.set_gender(demo::GENDER_FEMALE);

  // ---- 嵌套消息字段（通过 mutable_xxx() 获取指针后修改） ----
  demo::Person::Address* address = person.mutable_address();
  address->set_city("Beijing");
  address->set_street("Zhongguancun");

  // ---- repeated 字段（add_xxx() 追加元素） ----
  person.add_hobbies("reading");
  person.add_hobbies("coding");
  person.add_hobbies("hiking");

  // ---- map 字段（mutable_xxx() 得到可写 map，再按 key 赋值） ----
  (*person.mutable_scores())["math"] = 95;
  (*person.mutable_scores())["english"] = 88;

  // ---- oneof 字段：设置 email 会自动清空 phone ----
  person.set_email("alice@example.com");

  return person;
}

/**
 * @brief 演示序列化：把消息编码为二进制字节流，并与 JSON 文本比较体积。
 *
 * @param person 待序列化的消息。
 */
void DemoSerialize(const demo::Person& person) {
  std::string binary;
  if (!person.SerializeToString(&binary)) {
    std::cerr << "[error] 序列化失败" << std::endl;
    return;
  }

  // 使用 protobuf 的 JSON 工具，把同一个消息转成 JSON 文本，用于体积对比。
  std::string json;
  google::protobuf::util::MessageToJsonString(person, &json);

  std::cout << "===== 序列化结果 =====" << std::endl;
  std::cout << "protobuf 二进制大小 : " << binary.size() << " 字节" << std::endl;
  std::cout << "JSON 文本大小       : " << json.size() << " 字节" << std::endl;
  std::cout << "JSON 内容: " << json << std::endl;
}

/**
 * @brief 演示反序列化：从字节流恢复出消息，并校验关键字段。
 *
 * @param data 序列化后的二进制数据。
 */
void DemoParse(const std::string& data) {
  demo::Person person;
  if (!person.ParseFromString(data)) {
    std::cerr << "[error] 反序列化失败" << std::endl;
    return;
  }

  std::cout << "===== 反序列化结果 =====" << std::endl;
  std::cout << "name    = " << person.name() << std::endl;
  std::cout << "age     = " << person.age() << std::endl;
  std::cout << "gender  = " << person.gender() << std::endl;
  std::cout << "address = " << person.address().city() << ", "
            << person.address().street() << std::endl;

  std::cout << "hobbies = ";
  for (const std::string& h : person.hobbies()) {
    std::cout << h << " ";
  }
  std::cout << std::endl;

  std::cout << "scores  = ";
  for (const auto& [subject, score] : person.scores()) {
    std::cout << subject << ":" << score << " ";
  }
  std::cout << std::endl;

  // oneof 字段：用 has_xxx() 判断当前生效的是哪个。
  if (person.has_email()) {
    std::cout << "contact = email: " << person.email() << std::endl;
  } else if (person.has_phone()) {
    std::cout << "contact = phone: " << person.phone() << std::endl;
  }
}

}  // namespace

/**
 * @brief 程序入口：串联"构建 -> 序列化 -> 反序列化"的完整流程。
 *
 * @return 0 表示成功，非 0 表示失败。
 */
int main() {
  // 1. 构建消息
  demo::Person person = BuildPerson();

  // 2. 序列化为二进制
  std::string binary;
  if (!person.SerializeToString(&binary)) {
    std::cerr << "[error] 序列化失败" << std::endl;
    return 1;
  }
  DemoSerialize(person);

  // 3. 反序列化回来
  DemoParse(binary);

  return 0;
}
