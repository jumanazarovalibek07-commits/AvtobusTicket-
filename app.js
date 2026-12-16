// AvtobusTicket - Shaharlararo avtobus qatnovlari va bron qilish moduli
const reyslar = [
  { id: 101, yonalish: "Toshkent -> Samarqand", vaqt: "08:00", narx: 115000, jamiJoy: 51 },
  { id: 102, yonalish: "Toshkent -> Buxoro",    vaqt: "12:30", narx: 155000, jamiJoy: 51 },
  { id: 103, yonalish: "Toshkent -> Xiva",      vaqt: "18:00", narx: 220000, jamiJoy: 51 },
  { id: 104, yonalish: "Toshkent -> Urganch",   vaqt: "19:30", narx: 230000, jamiJoy: 51 }
];

// 51 o'rindiqli avtobus saloni holati
let bandOrindiqlar = {
  101: [3, 4],
  102: [1, 2, 15],
  103: [7, 8],
  104: []
};

let meningChiptalarim = [];

// Mavjud reyslarni izlash va filtrlash
function reyslarniIzlash(manzil) {
  return reyslar.filter(r => r.yonalish.toLowerCase().includes(manzil.toLowerCase()));
}

// Bo'sh o'rindiqlar sonini hisoblash
function boshJoylarSoni(reysId) {
  const reys = reyslar.find(r => r.id === reysId);
  if (!reys) return 0;
  const band = bandOrindiqlar[reysId] || [];
  return reys.jamiJoy - band.length;
}

// Chipta band qilish funksiyasi
function chiptaBandQilish(reysId, orindiq, yolovchiIsm, telefon) {
  const reys = reyslar.find(r => r.id === reysId);
  if (!reys) return { ok: false, xabar: "Reys topilmadi" };

  if (orindiq < 1 || orindiq > reys.jamiJoy) {
    return { ok: false, xabar: "Noto'g'ri o'rindiq raqami" };
  }

  if (bandOrindiqlar[reysId].includes(orindiq)) {
    return { ok: false, xabar: "Bu o'rindiq allaqachon band qilingan" };
  }

  bandOrindiqlar[reysId].push(orindiq);

  const yangiChipta = {
    reys: reys.yonalish,
    vaqt: reys.vaqt,
    orindiq: orindiq,
    ism: yolovchiIsm,
    telefon: telefon,
    narx: reys.narx
  };

  meningChiptalarim.push(yangiChipta);
  return { ok: true, chipta: yangiChipta };
}

// Foydalanuvchi chiptalarini olish
function chiptalarniKorish() {
  return meningChiptalarim;
}
