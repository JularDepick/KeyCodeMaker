import com.keycodemaker.KCM;

public class Example {
    public static void main(String[] args) {
        // 初始化：8位数字码
        KCM.init(8, KCM.CHARSET_NUM);

        // 生成单个码
        String code = KCM.generate();
        System.out.println("生成的码: " + code);

        // 批量生成
        String[] codes = KCM.generateBatch(5);
        System.out.println("批量生成:");
        for (String c : codes) {
            System.out.println("  " + c);
        }

        // 使用格式模板
        String formatted = KCM.generateWithFormat("XXXX-XXXX-XXXX");
        System.out.println("格式化码: " + formatted);

        // 添加前后缀
        String withAffixes = KCM.addAffixes(code, "COUPON-", "-2024");
        System.out.println("带前后缀: " + withAffixes);

        // 校验和
        String checksumCode = KCM.generateWithChecksum(KCM.CHECKSUM_LUHN);
        System.out.println("带校验和: " + checksumCode);
        System.out.println("校验结果: " + KCM.verifyChecksum(checksumCode, KCM.CHECKSUM_LUHN));

        // 保存码池
        int saved = KCM.savePool("codes.pool");
        System.out.println("保存了 " + saved + " 个码");
    }
}
