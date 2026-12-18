#include "core/hang_cho.h"

HangCho::~HangCho() { xoa_het(); }

HangCho::HangCho(HangCho&& khac) noexcept
    : dau_(khac.dau_), cuoi_(khac.cuoi_), so_luong_(khac.so_luong_) {
    khac.dau_ = khac.cuoi_ = nullptr;
    khac.so_luong_ = 0;
}

HangCho& HangCho::operator=(HangCho&& khac) noexcept {
    if (this != &khac) {
        xoa_het();
        dau_ = khac.dau_;
        cuoi_ = khac.cuoi_;
        so_luong_ = khac.so_luong_;
        khac.dau_ = khac.cuoi_ = nullptr;
        khac.so_luong_ = 0;
    }
    return *this;
}

void HangCho::xoa_het() {
    while (dau_ != nullptr) {
        Nut* tiep = dau_->sau;
        delete dau_;
        dau_ = tiep;
    }
    cuoi_ = nullptr;
    so_luong_ = 0;
}

bool HangCho::co(const std::string& ma) const {
    for (const Nut* p = dau_; p != nullptr; p = p->sau) {
        if (p->ma == ma) {
            return true;
        }
    }
    return false;
}

bool HangCho::vao(const std::string& ma) {
    if (ma.empty() || co(ma)) {
        return false;
    }
    Nut* moi = new Nut{ma, nullptr};
    if (cuoi_ == nullptr) {
        dau_ = moi;
    } else {
        cuoi_->sau = moi;
    }
    cuoi_ = moi;
    ++so_luong_;
    return true;
}

bool HangCho::lay_ra(std::string& ma) {
    if (dau_ == nullptr) {
        return false;
    }
    Nut* bo = dau_;
    ma = bo->ma;
    dau_ = bo->sau;
    if (dau_ == nullptr) {
        cuoi_ = nullptr;
    }
    delete bo;
    --so_luong_;
    return true;
}

bool HangCho::huy(const std::string& ma) {
    Nut* truoc = nullptr;
    for (Nut* p = dau_; p != nullptr; truoc = p, p = p->sau) {
        if (p->ma != ma) {
            continue;
        }
        (truoc == nullptr ? dau_ : truoc->sau) = p->sau;
        if (p == cuoi_) {
            cuoi_ = truoc;
        }
        delete p;
        --so_luong_;
        return true;
    }
    return false;
}

std::vector<std::string> HangCho::danh_sach() const {
    std::vector<std::string> kq;
    for (const Nut* p = dau_; p != nullptr; p = p->sau) {
        kq.push_back(p->ma);
    }
    return kq;
}
